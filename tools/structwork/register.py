"""Register many edited sources at once, without check.py: their objects were proven equal (objeq), so all that can have
changed are linker names. Those are replaced in decompiled.txt, symbols*.txt and the placement maps, then everything is
placed again and built once. What does not fit is refused: it needs the normal way (tools/intq2.py, `new.cpp:!Old.cpp`)."""
import collections
import glob
import hashlib
import json
import os
import re
import shutil
import sys
import time
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import coff  # noqa: E402
import layout  # noqa: E402
from structwork import gate, objeq, trees  # noqa: E402

EP = layout.RECON
RAW = os.path.join(layout.BUILD_EP1, 'out', 'ReleaseSRT', 'obj', 'srcraw')
_want = None


def _init(w):
    global _want
    _want = w


def _uses(name):
    try:
        o = coff.Obj(name if os.path.isabs(name) else os.path.join(RAW, name))
    except Exception:
        return name, None
    return name, [s.name for s in o.symbols.values() if s.cls != 3 and s.name in _want]      # a static name is no one else's


def complete(names):
    """does the last build have an object of every registered source?"""
    have = {os.path.splitext(f)[0].lower() for f in os.listdir(RAW) if f.lower().endswith('.obj')} if os.path.isdir(RAW) else set()
    return bool(have) and {os.path.splitext(p.rsplit('/', 1)[-1])[0].lower() for p in names.rows} <= have


def outdated(built, cache, changed, root):
    """sources and headers that are not as in the last build: what their objects ask for is then not known. built, cache: the two tables of
    tools/sync.py, {path: sha1} and {path: [size, mtime, sha1]}; changed: paths the edit itself touches"""
    out = []
    for rel, was in built.items():
        if rel.startswith(('src/', 'include/')) and rel not in changed:
            p = os.path.join(root, *rel.split('/'))
            if not os.path.isfile(p):
                out.append(rel)
                continue
            st, c = os.stat(p), cache.get(rel)
            if c and c[0] == st.st_size and c[1] == st.st_mtime_ns:
                now = c[2]
            else:
                with open(p, 'rb') as f:
                    now = hashlib.sha1(f.read()).hexdigest()
            if now != was:
                out.append(rel)
    return sorted(out)


def last_build(ref):
    """outdated() for this checkout; None when no build is recorded"""
    got = []
    for f in ('root_manifest.json', 'root_statcache.json'):
        try:
            with open(os.path.join(layout.WORK, f)) as h:
                got.append(json.load(h))
        except (OSError, ValueError):
            got.append({})
    if not got[0]:
        return None
    mine = trees.git('diff', '--name-only', '--no-renames', ref, '--', 'reconstruction').decode().split('\n')
    return outdated(got[0], got[1], {p[len('reconstruction/'):] for p in mine}, EP)


def outside(old, stems, jobs=2):
    """({name: objects of the last build that use it, without the sources `stems`}, [unreadable objects])"""
    used, bad = collections.defaultdict(set), []
    if old and os.path.isdir(RAW):
        fs = sorted(f for f in os.listdir(RAW) if f.lower().endswith('.obj') and os.path.splitext(f)[0].lower() not in stems)
        top = os.path.dirname(RAW)                           # libraries and the scaffold ask for names too
        fs += sorted(p for d in ('libs', 'libsrc', 'text', '.') for p in glob.glob(os.path.join(top, d, '*.obj')) if os.path.basename(p) != 'syms.obj')
        with ProcessPoolExecutor(jobs, initializer=_init, initargs=(set(old),)) as ex:
            for f, u in ex.map(_uses, fs, chunksize=200):
                if u is None:
                    bad.append(f)
                for x in u or ():
                    used[x].add(f)
    return used, bad


def stems_of(res):
    return {os.path.splitext(os.path.basename(r['path']))[0].lower() for r in res}


def short(used, limit=20):
    """for a report: how often the replaced names are used elsewhere, with three files each"""
    top = sorted(used, key=lambda a: (-len(used[a]), a))[:limit]
    return {'names': len(used), 'files': {a: {'count': len(used[a]), 'first': sorted(used[a])[:3]} for a in top}}


def link_notes(res, jobs=2):
    """What `check` says about linking, which comparing objects does not prove: a replaced name may be used elsewhere."""
    old = {a for r in res for a in r.get('ren', ())}
    if not old:
        return [], {}
    if not os.path.isdir(RAW) or not os.listdir(RAW):
        return ['linking: %d names replaced; not looked for in other files, this checkout has no built objects' % len(old)], {}
    used, bad = outside(old, stems_of(res), jobs)
    out = ['linking: %d of %d replaced names are used by files outside this set' % (len(used), len(old))]
    for a in sorted(used)[:20]:
        fs = sorted(used[a])
        out.append('  WARNING %s: %d files, %s' % (a[:90], len(fs), ' '.join(fs[:3])))
    out += ['  unreadable: %s' % ' '.join(bad[:5])] * bool(bad)
    return out, {a: sorted(f) for a, f in used.items()}


def read(rel):
    with open(os.path.join(EP, *rel.split('/')), encoding='latin-1', newline='') as f:
        return f.read()


def renumbered(text, rows):
    """(a placement map whose rows name sections by their place in the new object, [problems]). rows: {row number: (label, new label)}"""
    out, bad = text.splitlines(True), []
    for i, (old, new) in rows.items():
        i = int(i)                                           # (JSON makes the numbers strings)
        if i < len(out) and out[i].split()[1:2] == [old]:
            out[i] = out[i].replace(old, new, 1)
        else:
            bad.append('row %d is not about %s any more: check again' % (i + 1, old))
    return ''.join(out), bad


def without_void(text, r):
    """(a placement map without the rows about what the new object no longer has, how many): objplace stops at them. R: a copy to drop;
    N: another name for something the object asks for. A row about something placed (S, K, L) stays: its loss is an error. What a row N is
    about can be defined in the new object (an inline copy): that copy is dropped first, for objplace takes only what is asked for."""
    here, out, n, gone = set(r['defined'] + r['static']), [], 0, set()
    asked = here | set(r['undefined'] + r['weak'])           # (a row R makes the name undefined, a row N can follow it)
    placed = {l.split()[1] for l in text.splitlines() if l[:2] == 'S ' and len(l.split()) > 1}      # (an outdated row can get such a name)
    for l in text.splitlines(True):
        w = l.split()
        if len(w) > 1 and (w[0] == 'R' and w[1][0] != '.' and (w[1] not in here or w[1] in placed) or w[0] == 'N' and w[1] not in asked):
            n += 1
            continue
        if len(w) > 1 and w[0] in 'REU':
            gone.add(w[1])
        if len(w) > 2 and w[0] == 'N' and w[1] in r['defined'] and w[1] not in gone and w[1] not in placed:
            out.append('R %s%s' % (w[1], l[len(l.rstrip('\r\n')):] or '\n'))
            gone.add(w[1])
        out.append(l)
    return ''.join(out), n


def orphans(names, res, everywhere):
    """names of symbols_placeholder.txt (address 0, for discarded code) that no object asks for or defines any more. everywhere: {name: objects}
    of the last build without the sources of `res`"""
    return {x for x in names if not everywhere.get(x)} - {x for r in res for x in r['undefined'] + r['defined'] + r['weak']}


def plan(res, jobs=2, purge=True):
    """({file below reconstruction/: new text}, [problems], counts)"""
    bad, n = [], collections.Counter()
    names = objeq.Names()
    per, new = {}, collections.defaultdict(set)
    for r in res:
        src = r['path'][len('reconstruction/'):]
        if r['verdict'] != 'EQUAL' and not r.get('accepted'):
            bad.append('%s: %s' % (src, r['verdict']))
        per[src] = r
        for a, b in r['ren'].items():
            if a in r['was_defined'] and len(b) > 1:
                bad.append('%s: %s would get two names' % (src, a))
            new[a] |= set(b)
    zero = {w[2] for w in map(str.split, read('symbols_placeholder.txt').split('\n')) if len(w) > 2 and w[0] == '00000000'}
    used, broken = outside(set(new) | zero, stems_of(res), jobs)      # old names that files outside the batch still use
    bad += ['unreadable object %s' % f for f in broken]
    if new:
        for r in res:                                        # or that files of the batch keep
            for x in set(r['undefined']) & set(new):
                used[x].add(r['path'])
    out, placed = {}, {src: set(names.map(os.path.splitext(src.rsplit('/', 1)[-1])[0])[0]) for src in per}

    def ren(src, name):
        b = per[src]['ren'].get(name) if src in per else None
        if b and len(b) > 1 and name in placed[src]:
            bad.append('%s: %s would get two names' % (src, name))
        return b[0] if b else name
    # rows that belong to one source
    lines = read('decompiled.txt').split('\n')
    where = {}                                               # name -> (address, kind) by our sources, after
    for i, l in enumerate(lines):
        m = re.match(r'^(([0-9A-F]{8}) \S+ (\w+)\s+#\s+)(\S+)(\s+)(src/\S+)(\r?)$', l)
        if m:
            x = ren(m.group(6), m.group(4))
            if x != m.group(4):
                lines[i], n['decompiled.txt'] = m.group(1) + x + ''.join(m.group(5, 6, 7)), n['decompiled.txt'] + 1
            where.setdefault(m.group(4), (int(m.group(2), 16), 'F' if m.group(3) == 'text' else 'D'))
    out['decompiled.txt'] = '\n'.join(lines)
    lines, defs, moved = read('symbols_src.txt').split('\n'), collections.defaultdict(set), set()
    for i, l in enumerate(lines):
        m = re.match(r'^(\S+ X )(\S+)(\s+#\s+)(src/\S+)(\r?)$', l)
        if m:
            x = ren(m.group(4), m.group(2))
            if x != m.group(2):
                lines[i], n['symbols_src.txt'] = m.group(1) + x + ''.join(m.group(3, 4, 5)), n['symbols_src.txt'] + 1
                moved.add(x)
            defs[x].add(m.group(4))
    out['symbols_src.txt'] = '\n'.join(lines)
    for r in res:
        for a, b in r['ren'].items():
            for x in b:
                if a in r['was_defined'] and x in moved and len(defs[x]) > 1:      # (sources that share a vtable did before)
                    bad.append('%s would be defined by %s' % (x, ' and '.join(sorted(defs[x])[:3])))
    # addresses of names
    sym, rows = {}, read('symbols.txt').split('\n')
    for l in rows:
        w = l.split()
        if len(w) > 2 and l[0] != '#':
            sym.setdefault(w[2], (int(w[0], 16), w[1]))
    keep, add = [], []

    def put(name, va, kind):
        if name in sym:
            if sym[name][0] != va:
                bad.append('%s is bound to %08X, needed at %08X' % (name, sym[name][0], va))
            return sym[name][1]
        if name in names.at and name not in new and names.at[name] != va:
            bad.append('%s is known at %08X, needed at %08X' % (name, names.at[name], va))
        sym[name] = (va, kind)
        add.append('%08X %s %s' % (va, kind, name))
        n['symbols.txt, added'] += 1
        return kind
    for l in rows:
        w = l.split()
        if len(w) > 2 and l[0] != '#' and w[2] in new and w[2] not in used:
            n['symbols.txt, removed'] += 1
            sym.pop(w[2], None)
        else:
            keep.append(l)
    alias = collections.defaultdict(dict)                    # source -> {name: name for the other kind}
    for src, r in per.items():
        game = src.split('/')[1] in layout.GAMECODE_SETS
        gone = set(r['was_defined'])
        for a, b in r['ren'].items():
            at = where.get(a)
            if a in gone and a in used and at:               # defined here so far, still wanted elsewhere under the old name
                put(a, *at)
        # what the new object leaves to the linker: undefined names, copies the map drops, and copies drops.txt drops by a name that
        # is new for the address (`bind`): without a row the copy stays and is linked as well
        dropped = names.map(os.path.splitext(src.rsplit('/', 1)[-1])[0])[1]
        for x in sorted(set(r['undefined']) | {x for a in dropped for x in r['ren'].get(a, ())} |
                        {x for b in r['ren'].values() for x in b if x in r['bind'] and x in r['defined']}):
            olds = [a for a, b in r['ren'].items() if x in b]
            va = r['bind'].get(x) or next((names.at[a] for a in olds if a in names.at), None)
            if not olds or not va or game and x in names.game or defs.get(x):
                continue
            if x in names.at and x not in sym and names.at[x] == va:
                continue                                     # a library defines it
            kind = r['kind'].get(x, 'D')
            if put(x, va, kind) != kind:
                alias[src][x] = '%s$%s' % (x, kind)
                put(alias[src][x], va, kind)
    bad += without_address(res, names, set(sym), {w[4] for w in map(str.split, out['decompiled.txt'].split('\n')) if len(w) > 5 and w[3] == '#'} | set(defs),
                           ren)
    end = keep.pop() if keep and keep[-1] == '' else None
    cr = '\r' if keep and keep[-1].endswith('\r') else ''
    out['symbols.txt'] = '\n'.join(keep + [x + cr for x in sorted(add)] + ([end] if end is not None else []))
    # names only discarded code mentions still need a value
    text = read('symbols_placeholder.txt')
    if purge and complete(names) and not broken:
        old = orphans(zero, res, used) - {w for f in glob.glob(os.path.join(EP, 'place', 'srcinc*.rsp')) + [os.path.join(EP, 'place', 'libs', 'includes.txt')]
                                          for w in re.findall(r'(?i)/include:"?([^\s"]+)', open(f, encoding='latin-1').read() if os.path.exists(f) else '')}
        if old:
            text = ''.join(l for l in text.splitlines(True) if len(l.split()) < 3 or l.split()[2] not in old)
            out['symbols_placeholder.txt'], n['symbols_placeholder.txt, removed'] = text, len(old)
    known = {l.split()[2] for l in text.split('\n') if len(l.split()) > 2} | set(sym) | set(names.at) | set(defs)
    more = sorted({x for r in res for x in r['undefined'] if x in {b for v in r['ren'].values() for b in v} or
                   x not in names.at} - known)
    if more:
        cr = '\r' if '\r\n' in text else ''
        out['symbols_placeholder.txt'] = text + ''.join('00000000 D %s%s\n' % (x, cr) for x in more)
        n['symbols_placeholder.txt, added'] = len(more)
    for src, r in per.items():
        p = 'place/src/%s.map' % os.path.splitext(src.rsplit('/', 1)[-1])[0]
        have = os.path.exists(os.path.join(EP, *p.split('/')))
        text = read(p) if have else ''
        t, wrong = renumbered(text, r.get('rows') or {})
        bad += ['%s: %s' % (p, x) for x in wrong]
        n['rows of maps, renumbered'] += len(r.get('rows') or {})
        t = re.sub(r'(?m)(?<=^[SLRNK] )\S+', lambda m: ren(src, m.group(0)), t)
        t, void = without_void(t, r)
        n['rows of maps, removed'] += void
        for x, y in sorted(alias[src].items()):
            if 'N %s ' % x not in t:
                t += 'N %s %s\n' % (x, y)
        if t != text:
            out[p], n['maps'] = t, n['maps'] + 1
    return {k: v for k, v in out.items() if k not in ('decompiled.txt', 'symbols_src.txt', 'symbols.txt') or v != read(k)}, bad, n


def without_address(res, names, bound, placed, ren):
    """[problem] for each name the kept part of a new object refers to that has no address after registration. An inline copy of that name
    would be linked and shift what follows. bound: names of symbols.txt; placed: names our sources define; both after registration"""
    out = []
    removed = {l.split()[2] for l in read('symbols.txt').split('\n') if len(l.split()) > 2 and l[0] != '#'} - bound
    old = {n for v in names.rows.values() for _, n in v} - placed
    for r in res:
        src = r['path'][len('reconstruction/'):]
        own, _, alias = names.map(os.path.splitext(src.rsplit('/', 1)[-1])[0])
        own = {ren(src, x) for x in own}
        for x in r.get('asks', ()):
            y = alias.get(x, x)
            if not (y in bound or y in placed or x in own or src.split('/')[1] in layout.GAMECODE_SETS and y in names.game or
                    y in names.at and y not in removed and y not in old):
                out.append('%s: %s has no address: %s' % (src, x, 'its inline copy would be linked' if x in r['defined'] else 'unresolved'))
    return out


def apply(texts, folder):
    """write, keeping what was there in `folder`"""
    for rel, t in texts.items():
        p, s = os.path.join(EP, *rel.split('/')), os.path.join(folder, *rel.split('/'))
        os.makedirs(os.path.dirname(s), exist_ok=True)
        if os.path.exists(p):
            shutil.copyfile(p, s)
        else:
            open(s + '.absent', 'w').close()
        with open(p, 'w', encoding='latin-1', newline='') as f:
            f.write(t)


def undo(folder):
    for d, _, fs in os.walk(folder):
        for f in fs:
            p = os.path.join(d, f)
            q = os.path.join(EP, os.path.relpath(p, folder))
            if f.endswith('.absent'):
                os.remove(q[:-7])
            else:
                shutil.copyfile(p, q)


def run(ref, res, jobs=2, build=True, say=print):
    """True when registered (and built identical)"""
    lock = os.path.join(layout.WORK, '.intq2.lock')
    try:
        fd = os.open(lock, os.O_CREAT | os.O_EXCL | os.O_WRONLY)
    except FileExistsError:
        raise trees.Fail('%s exists: an integration is running' % lock)
    os.write(fd, b'pid %d' % os.getpid())
    os.close(fd)
    try:
        late = last_build(ref)
        if late:
            say('note, the last build here was made from other sources (%d files, %s ...): names that only they use can be missed, and the build then '
                'reports them as unresolved. Build first to be sure. Names without an address are kept' % (len(late), ', '.join(late[:3])))
        texts, bad, n = plan(res, jobs, late == [])
        say('names: %s' % (dict(n) or 'nothing to change'))
        if bad:
            say('REFUSED, nothing written:\n  ' + '\n  '.join(bad[:40]) + ('\n  ... %d in all' % len(bad) if len(bad) > 40 else ''))
            return False
        save = os.path.join(trees.ROOT, '.local', 'structural', 'register', time.strftime('%m%d%H%M%S'))
        apply(texts, save)
        rows = gate.ledger(ref)
        if any(v[2] for v in rows.values()):
            undo(save)
            say('REFUSED: rows of decompiled.txt would be lost: %s' % rows)
            return False
        if not build:
            say('registered, not built; the old files are in %s' % save)
            return True
        argv, sys.argv = sys.argv, ['struct']
        os.environ['INTQ_MODE'] = 'serial'
        import intq2
        sys.argv = argv
        ok = intq2.full_check('struct register, %d sources' % len(res))
        same = ok and open(os.path.join(layout.WORK, 'built.exe'), 'rb').read() == open(os.path.join(layout.WORK, 'reference.exe'), 'rb').read()
        if not same:
            undo(save)
            say('NOT IDENTICAL: names restored, the edited sources are still there (work/intq_fullcheck.log)')
            with open(os.path.join(layout.WORK, 'intq_fullcheck.log'), encoding='utf-8', errors='replace') as f:
                for x in intq2.build_errors(f.read()):
                    say('  ' + x)
        else:
            say('IDENTICAL, %d sources; the old name files are in %s' % (len(res), save))
        return same
    finally:
        os.remove(lock)
