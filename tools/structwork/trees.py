"""The source before and after: which files changed, which files that reaches, and both compiled exactly as build.bat does,
in a folder of their own (buildroot/try/struct/<pid>), so nothing the build uses is touched."""
import collections
import hashlib
import io
import json
import os
import re
import shutil
import subprocess
import sys
import tarfile
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import flagcheck  # noqa: E402
import layout  # noqa: E402
from shell import SH  # noqa: E402
from structnotes import cxx  # noqa: E402
from structwork import objeq  # noqa: E402

ROOT = layout.ROOT
SRC, INC = 'reconstruction/src/', 'reconstruction/include/'
CHUNK = 40
RSP = {'game': '@flags.rsp', 'o1': '@flags_o1.rsp', 'eh': '@flags.rsp /EHsc', 'o1eh': '@flags_o1.rsp /EHsc', 'od': '@flags_od.rsp'}
INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*(?:["<]([^">\n]+)[">]|(\S+))', re.M)

IDENT = re.compile(r'^(?:\?|_|@)?([A-Za-z_]\w*)')


LINKER = re.compile(r'\?([A-Za-z_]\w*)@((?:[A-Za-z_]\w*@)*)@')


def pasted(macro, name):
    """can this macro, '(a, b) text', put the name together with ##?"""
    params = re.match(r'\(([^()]*)\)', macro)
    params = set(re.findall(r'\w+', params.group(1))) if params else set()
    return any(re.fullmatch(''.join(r'\w*' if p in params else re.escape(p) for p in re.findall(r'\w+', c)), name)
               for c in re.findall(r'\w*(?:\s*##\s*\w*)+', macro))


def meant_before(name, text, heads):
    """Could the source before the edit already have meant something by this linker name? False only when that is impossible: nothing in
    the file or in the headers it includes (`heads`: their text) declares a function of this name in this class, or outside all classes."""
    m = LINKER.match(name)
    if not m:
        return True
    method, scope = m.group(1), m.group(2).split('@')[:-1]
    s = cxx.Source(text)
    word = re.compile(r'\b%s\b' % re.escape(method))
    if any(word.search(t) or pasted(t, method) for t in s.macros.values()):
        return True
    if scope:
        cls = scope[0]
        if re.search(r'\b%s\b' % cls, heads) and word.search(heads):
            return True
        if len(re.findall(r'\b%s\b' % cls, s.mask)) == 0:
            return False
        if len(scope) > 1 or re.search(r'\b(?:typedef|using)\b[^;]*\b%s\s*;' % cls, s.mask) or re.search(r'\b%s\s*::\s*%s\b' % (cls, method), s.mask):
            return True
        bodies = re.findall(r'\b(?:class|struct|union)\s+(?:__declspec\s*\([^()]*\)\s*)?%s\b[^;{}()]*\{' % cls, s.mask)
        return len(bodies) != (cls in s.types) or bool(bodies and word.search(clean_body(s, cls)))
    if word.search(heads):
        return True
    inside = [(s.mask.index('{', a), e) for _, _, a, e in s.types.values()]
    for m in word.finditer(s.mask):
        if any(a < m.start() < e and 'friend' not in s.mask[a:e] for a, e in inside):
            continue                                           # a member of some class
        if not re.search(r'(?:\w\s*::|->|\.)\s*\Z', s.mask[max(0, m.start() - 40):m.start()]):
            return True
    return False


def clean_body(source, name):
    _, _, a, e = source.types[name]
    return source.mask[a:e]


def closure(text, folder):
    """the text of all project headers a source includes, found by file name"""
    out, todo, seen = [], [text], set()
    while todo:
        for a, _ in INCLUDE.findall(todo.pop()):
            a = a.replace('\\', '/').lstrip('./')
            if a and a not in seen:
                seen.add(a)
                for p in (os.path.join(folder, a), os.path.join(folder, 'stl', a)):
                    if os.path.isfile(p):
                        with open(p, encoding='latin-1') as f:
                            out.append(f.read())
                        todo.append(out[-1])
                        break
    return '\n'.join(out)


class Fail(Exception):
    pass


def git(*args, data=None):
    r = subprocess.run(['git', '-C', ROOT] + list(args), input=data, capture_output=True)
    if r.returncode:
        raise Fail('git %s: %s' % (args[0], r.stderr.decode(errors='replace').strip()[:300]))
    return r.stdout


def old_texts(ref, paths):
    """{path: bytes or None} at a commit"""
    out, paths = {}, list(paths)
    if not paths:
        return out
    raw, i = git('cat-file', '--batch', data=''.join('%s:%s\n' % (ref, p) for p in paths).encode()), 0
    for p in paths:
        j = raw.index(b'\n', i)
        head = raw[i:j].split()
        if head[-1] == b'missing':
            out[p], i = None, j + 1
        else:
            n = int(head[-1])
            out[p], i = raw[j + 1:j + 1 + n], j + 2 + n
    return out


def old_tables(ref):
    """{file below reconstruction/: its text at `ref`} for the name files and placement maps that differ now: the old objects go with those"""
    top = 'reconstruction/'
    fs = git('diff', '--no-renames', '--name-only', ref, '--', *[top + f for f in objeq.INPUTS + ['place/src']]).decode().splitlines()
    return {p[len(top):]: (t or b'').decode('latin-1') for p, t in old_texts(ref, fs).items()}


def new_text(path):
    try:
        with open(os.path.join(ROOT, path), 'rb') as f:
            return f.read()
    except OSError:
        return None


def changed(ref):
    """[(status letter, path)] of the working tree against a commit, untracked files included"""
    out, f = [], git('diff', '--name-status', '--no-renames', '-z', ref, '--', 'reconstruction').decode().split('\0')
    out += [(f[i], f[i + 1]) for i in range(0, len(f) - 1, 2)]
    out += [('A', p) for p in git('ls-files', '-o', '--exclude-standard', '-z', '--', 'reconstruction').decode().split('\0') if p]
    return out


def is_source(p):
    return p.startswith(SRC) and layout.is_source(os.path.basename(p))


def _names_in(path):
    with open(path, encoding='latin-1') as f:
        text = f.read()
    return {(a.replace('\\', '/').rsplit('/', 1)[-1] if a else '*').lower() for a, _ in INCLUDE.findall(text)} if '#' in text else set()


def includers(headers, root=None):
    """Sources that include one of the headers, directly or not. By file name only, so rather too many than too few."""
    root = root or ROOT
    everything = any(h.startswith(INC + 'stl/') for h in headers)       # STLport's own headers include those
    want = {h.rsplit('/', 1)[-1].lower() for h in headers} | {'*'}
    heads, srcs = {}, {}
    for base, out in ((INC, heads), (SRC, srcs)):
        for d, _, fs in os.walk(os.path.join(root, base)):
            for f in fs:
                p = os.path.join(d, f)
                out[os.path.relpath(p, root).replace(os.sep, '/')] = p
    with ThreadPoolExecutor(8) as ex:
        hn, sn = [dict(zip(m, ex.map(_names_in, m.values(), chunksize=200))) for m in (heads, srcs)]
    while True:
        more = {p.rsplit('/', 1)[-1].lower() for p, n in hn.items() if n & want} - want
        if not more:
            break
        want |= more
    return sorted(p for p, n in sn.items() if (everything or n & want) and is_source(p))


def scope(ref, files=None):
    """(changed files, sources to compile): the changed sources and all that include a changed header"""
    ch = [(s, p) for s, p in changed(ref) if p.startswith((SRC, INC))]
    if files:
        want = {os.path.relpath(os.path.abspath(f), ROOT).replace(os.sep, '/') for f in files}
        nowhere = [p for p in want if not os.path.exists(os.path.join(ROOT, p)) and p not in {q for _, q in ch}]
        if nowhere:
            raise Fail('no such file: %s' % ' '.join(sorted(nowhere))[:300])
        if not want & {p for _, p in ch}:
            raise Fail('none of these files differs from %s. If the change is committed, name the commit before it: --base COMMIT, or --shard S for the base of the shard' % ref)
        left = [p for s, p in ch if p.startswith(INC) and p not in want]
        if left:
            raise Fail('headers changed too, name them or give no files: %s' % ' '.join(left)[:300])
        ch = [(s, p) for s, p in ch if p in want]
    heads = [p for s, p in ch if p.startswith(INC)]
    todo = {p for s, p in ch if is_source(p) and s != 'D'}
    if heads:
        todo |= set(includers(heads))
    return ch, sorted(todo)


def sample(ref, files, n):
    """(changed files, sources to compile, how many a full check compiles), for trying a form: the named sources, else n of all, edited ones
    first, then in turn from every folder of src/ (they have different compilers and options). Headers are taken as they are now."""
    ch, todo = scope(ref)
    if files:
        want = {os.path.relpath(os.path.abspath(f), ROOT).replace(os.sep, '/') for f in files}
        no = sorted(want - set(todo) - {p for _, p in ch})
        if no:
            raise Fail('%s does not depend on the change' % ' '.join(no)[:300])
        if want & set(todo):
            return ch, sorted(want & set(todo)), len(todo)
    edited, by = [p for _, p in ch if p in todo], collections.defaultdict(list)
    for p in sorted(set(todo) - set(edited), key=lambda p: hashlib.sha256(p.encode()).hexdigest()):
        by[p[len(SRC):].split('/')[0]].append(p)
    rest = [p for _, p in sorted((i, p) for l in by.values() for i, p in enumerate(l))]
    return ch, sorted((edited + rest)[:n]), len(todo)


def side(top, sources, texts, inc_ref):
    """lay out one side like the build tree"""
    os.makedirs(os.path.join(top, 'srcraw'))
    for f in ('build.bat', 'flags.rsp', 'flags_o1.rsp', 'flags_od.rsp'):
        shutil.copyfile(os.path.join(layout.RECON, f), os.path.join(top, f))
    if inc_ref:
        with tarfile.open(fileobj=io.BytesIO(git('archive', '--format=tar', inc_ref, '--', INC.rstrip('/')))) as t:
            t.extractall(top, filter='data')
        os.rename(os.path.join(top, 'reconstruction', 'include'), os.path.join(top, 'include'))
    else:
        shutil.copytree(os.path.join(ROOT, INC), os.path.join(top, 'include'))
    for p in sources:
        d = os.path.join(top, *p[len('reconstruction/'):].split('/'))
        os.makedirs(os.path.dirname(d), exist_ok=True)
        with open(d, 'wb') as f:
            f.write(texts[p])
        why = flagcheck.problem(d, must_be_strict=p[len(SRC):].split('/')[0] in flagcheck.STRICT_SETS)
        if why:
            raise Fail('%s: %s' % (p, why))


def compile_side(top, sources, jobs):
    """Compile with build.bat's own commands. Returns {source: error lines}."""
    win = 'C:\\SimCity4\\' + os.path.relpath(top, layout.BUILDROOT).replace('/', '\\')
    by = collections.defaultdict(list)
    for p in sources:
        by[p[len(SRC):].split('/')[0]].append(p[len('reconstruction/'):].replace('/', '\\'))
    work = [(s, q[i:i + CHUNK]) for s, q in by.items() for i in range(0, len(q), CHUNK)]

    def run(a):
        k, (s, q) = a
        if s in RSP:
            with open(os.path.join(top, 'l%d.rsp' % k), 'w') as f:
                f.write('\n'.join(q))
            cmd = ['cl /nologo /c %s /Fosrcraw\\ @l%d.rsp >o%d.txt 2>&1' % (RSP[s], k, k)]
        else:
            cmd = ['call build.bat /sub %ssrc %s >>o%d.txt 2>&1' % (s, p, k) for p in q]
        with open(os.path.join(top, 'j%d.bat' % k), 'w', newline='\r\n') as f:
            f.write('\n'.join(['@echo off', 'call "C:\\Program Files\\Microsoft Visual Studio .NET 2003\\Common7\\Tools\\vsvars32.bat" >nul',
                               'cd /d ' + win, 'set OBJ=.'] + cmd) + '\n')
        r = subprocess.run([SH, os.path.join(ROOT, 'tools', 'cbox.sh'), 'run', 'cmd', '/c', '%s\\j%d.bat' % (win, k)], capture_output=True)
        o = os.path.join(top, 'o%d.txt' % k)
        if not os.path.exists(o):
            raise Fail('the build container did not run (%s, exit code %d): %s' % (
                layout.box_name(), r.returncode, (r.stdout + r.stderr).decode(errors='replace').strip()[-400:] or
                'it gave no reason; look at `docker ps -a` and `./sc4 doctor`'))
        with open(o, encoding='latin-1') as f:
            return f.read()
    with ThreadPoolExecutor(jobs) as ex:
        logs = list(ex.map(run, enumerate(work)))
    bad = {}
    for p in sources:
        stem = os.path.splitext(os.path.basename(p))[0]
        if not os.path.exists(os.path.join(top, 'srcraw', stem + '.obj')):
            b = os.path.basename(p).lower()
            bad[p] = [l.strip()[-200:] for t in logs for l in t.splitlines() if b in l.lower() and ' error ' in l][:3] or ['no object']
    return bad


STORE = os.path.join('.local', 'structural', 'check')


def fingerprint(ref, files=None):
    """A hash of everything the object check depends on: both versions of the sources and of all headers, build script, options,
    compilers and libraries, name files and maps, this code, the image of the build container. None when that cannot be told."""
    r = subprocess.run(['docker', 'image', 'inspect', '-f', '{{.Id}}', os.environ.get('SC4_IMG', 'icl-vs2003:latest')], capture_output=True)
    if r.returncode or not r.stdout.strip():
        return None
    ch, todo = scope(ref, files)
    old, h = old_texts(ref, todo), hashlib.sha256()

    def add(name, data):
        h.update(('%s %s\n' % (name, 'none' if data is None else hashlib.sha256(data).hexdigest())).encode())
    add('image', r.stdout)
    add('headers before', git('rev-parse', '%s:%s' % (ref, INC.rstrip('/'))))
    for s, p in ch:
        add('%s %s' % (s, p), new_text(p))
    for p in todo:
        add('before ' + p, old[p])
        add('after ' + p, new_text(p))
    recon = 'reconstruction/'
    fs = [recon + f for f in objeq.INPUTS + ['build.bat', 'flags.rsp', 'flags_o1.rsp', 'flags_od.rsp']]
    fs += [recon + 'place/src/%s.map' % os.path.splitext(os.path.basename(p))[0] for p in todo]
    fs += ['tools/' + f for f in ('coff.py', 'layout.py', 'flagcheck.py', 'cbox.sh', 'cjob.py', 'cserve.ps1', 'structnotes/cxx.py', 'structwork/objeq.py', 'structwork/trees.py')]
    for f in fs:
        add(f, new_text(f))
    for f, t in sorted(old_tables(ref).items()):
        add('before ' + f, t.encode('latin-1'))
    todo = [os.path.join(d, f) for top in (os.path.join(ROOT, INC), os.path.join(layout.BUILDROOT, 'ThirdParty')) for d, _, l in os.walk(top) for f in l]
    with ThreadPoolExecutor(4) as ex:
        for p, x in sorted(zip(todo, ex.map(new_text, todo))):
            add(os.path.relpath(p, ROOT), x)
    return h.hexdigest()


def stored(key):
    """what a check with exactly these inputs found, or None"""
    try:
        with open(os.path.join(ROOT, STORE, key + '.json'), encoding='utf-8') as f:
            return json.load(f)
    except (OSError, ValueError):
        return None


def store(key, res):
    d = os.path.join(ROOT, STORE)
    os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, key + '.new'), 'w', encoding='utf-8') as f:
        json.dump(res, f)
    os.replace(os.path.join(d, key + '.new'), os.path.join(d, key + '.json'))
    for f in sorted((os.path.join(d, f) for f in os.listdir(d)), key=os.path.getmtime)[:-4]:
        os.remove(f)


def check(ref, files=None, jobs=2, keep=False, say=lambda s: None, proof=None, only=None):
    """(changes, [result of objeq.job]) for every source the change reaches; compile errors as verdict ERROR. proof: 'keep' stores the
    result under the hash of its inputs, 'use' takes a stored one when every input is still the same. only: a result of `sample`."""
    key = fingerprint(ref, files) if proof else None
    if proof == 'use' and key:
        res = stored(key)
        if res is not None:
            say('objects: the check of these %d sources is taken from verify, every input has the same hash' % len(res))
            return scope(ref, files)[0], res
    ch, res = compare(ref, files, jobs, keep, say, only)
    if key and not any(r['verdict'] == 'ERROR' for r in res) and fingerprint(ref, files) == key:
        store(key, res)
    return ch, res


def compare(ref, files, jobs, keep, say, only=None):
    ch, todo = only[:2] if only else scope(ref, files)
    gone = [p for s, p in ch if s == 'D' and is_source(p)]
    old = old_texts(ref, todo)
    res = [dict(path=p, verdict='DIFFERENT', diff=['the file was removed'], unsure=[]) for p in gone]
    fresh = [p for p in todo if old[p] is None]
    res += [dict(path=p, verdict='UNDECIDED', diff=[], unsure=['new file: nothing to compare with']) for p in fresh]
    todo = [p for p in todo if old[p] is not None]
    if not todo:
        return ch, res
    top = os.path.join(layout.BUILDROOT, 'try', 'struct', str(os.getpid()))
    shutil.rmtree(top, ignore_errors=True)
    try:
        say('compiling %d sources before and after' % len(todo))
        side(os.path.join(top, 'a'), todo, old, ref)
        side(os.path.join(top, 'b'), todo, {p: new_text(p) for p in todo}, None)
        ea = compile_side(os.path.join(top, 'a'), todo, jobs)
        eb = compile_side(os.path.join(top, 'b'), todo, jobs)
        res += [dict(path=p, verdict='ERROR', diff=eb.get(p) or ['the old source does not compile: ' + ea[p][0]], unsure=[])
                for p in todo if p in ea or p in eb]
        work = []
        for p in todo:
            if p not in ea and p not in eb:
                o = os.path.join('srcraw', os.path.splitext(os.path.basename(p))[0] + '.obj')
                work.append((p, os.path.join(top, 'a', o), os.path.join(top, 'b', o),
                             p[len(SRC):].split('/')[0] in layout.GAMECODE_SETS))
        say('comparing')
        tables = old_tables(ref)
        if len(work) > 60 and jobs > 1:
            with ProcessPoolExecutor(jobs, initializer=objeq.start, initargs=(tables,)) as ex:
                res += list(ex.map(objeq.job, work, chunksize=20))
        else:
            objeq.start(tables)
            res += [objeq.job(w) for w in work]
        for r in res:                                        # a "new" name that the file already had for something else
            words = heads = None
            for a, b in r.get('ren', {}).items():
                for n in b:
                    x, y = [IDENT.search(z) for z in (a, n)]
                    if n in r['bind'] and x and y and x.group(1) != y.group(1):
                        s, u = [re.search(r'_([0-9A-F]{8})\Z', z.group(1)) for z in (x, y)]
                        if u and int(u.group(1), 16) != r['bind'][n] and not (s and s.group(1) == u.group(1)):
                            r['unsure'].append('%s names %08X, but carries another address' % (n[:60], r['bind'][n]))
                            r['verdict'] = 'UNDECIDED' if r['verdict'] == 'EQUAL' else r['verdict']
                        words = words or set(re.findall(r'\w+', old[r['path']].decode('latin-1')))
                        if n in r.get('had', ()) or y.group(1) in words:
                            text = old[r['path']].decode('latin-1').replace('\r\n', '\n')
                            heads = closure(text, os.path.join(top, 'a', 'include')) if heads is None else heads
                            if n not in r.get('had', ()) and not meant_before(n, text, heads):
                                continue
                            r['unsure'].append('%s took the place of %s, and both names were in the file before' % (n[:60], a[:60]))
                            r['verdict'] = 'UNDECIDED' if r['verdict'] == 'EQUAL' else r['verdict']
        one = {}                                             # a new name has one address in the whole program
        for r in res:
            for n, va in r.get('bind', {}).items():
                q = one.setdefault(n, (va, r['path']))
                if q[0] != va:
                    r['verdict'] = 'DIFFERENT'
                    r['diff'].append('%s is %08X here and %08X in %s' % (n[:70], va, q[0], q[1].rsplit('/', 1)[-1]))
        return ch, res
    finally:
        if not keep:
            shutil.rmtree(top, ignore_errors=True)
