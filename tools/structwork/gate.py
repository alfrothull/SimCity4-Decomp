"""What a structural patch may do: paths and content (gate), issues per file (ratchet), functions kept (ledger), and the
shards that say which files are whose (deal). A pull request of a contributor needs no shard: `contribution` makes one from fixed rules."""
import collections
import json
import os
import re
import shutil
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import struct_history  # noqa: E402
from structnotes import cxx, index, rules as rulefiles, status  # noqa: E402
from structwork import lost, original, trees, vslots  # noqa: E402

SRC, INC = trees.SRC, trees.INC
LIMIT = {
    'inline assembly': r'\b(?:_{0,2}asm|_{1,2}emit|naked)\b',
    'volatile': r'\bvolatile\b',
    '#import': r'^[ \t]*#[ \t]*import\b',
    'STLport define': r'^[ \t]*#[ \t]*(?:define|undef)[ \t]+_*STLP?\w*',
    'define of a reserved or SC4_SUPPORTS name': r'^[ \t]*#[ \t]*(?:define|undef)[ \t]+(?:_\w+|SC4_SUPPORTS\w*|private|protected)\b',
    'token pasting': r'##',
    '#line, _Pragma or a trigraph': r'^[ \t]*#[ \t]*line\b|\b_{1,2}[Pp]ragma\b|\?\?[=/\'()!<>-]',
    '__declspec': r'\b__declspec\b',
    'macro in #include': r'^[ \t]*#[ \t]*include[ \t]+[A-Za-z_]',
}
LIMIT = {k: re.compile(v, re.M) for k, v in LIMIT.items()}
CXX = ('.cpp', '.cc', '.c', '.h', '.hpp', '.inl')
PRAGMA = re.compile(r'^[ \t]*#[ \t]*pragma\b[^\n]*', re.M)
KEEP = re.compile(r'^[ \t]*//[ \t]*(?:@place\b|flags:)[^\n]*|^[^\n]*\b(?:origin:|[Ll]icen[cs]e|[Cc]opyright)[^\n]*', re.M)


TABLES = ['reconstruction/decompiled.txt', 'reconstruction/symbols.txt', 'work/fndb.tsv', 'work/gx/classtables/vtables.tsv', 'work/gx/classtables/names.tsv']


def count(items):
    return collections.Counter(' '.join(x.split()) for x in items)


def content(path, old, new, shard):
    """why this change of one file is refused"""
    out = []
    a, b = [(x or b'').decode('latin-1') for x in (old, new)]
    for w, x in (('\\r\\n', '\r\n'), ('\\n', '\n'), ('\\r', '\r')):
        def has(t):
            return x in (t if len(x) == 2 else t.replace('\r\n', ''))
        if old is not None and has(b) and not has(a):
            out.append('line endings: %s is new in this file' % w)
    if not path.lower().endswith(CXX):                         # a table or a document: the rest is about C++
        return out
    if re.search(r'[^\t\n\r\x20-\x7e]', b) and not re.search(r'[^\t\n\r\x20-\x7e]', a):
        out.append('a character outside printable ASCII')
    a, b = a.replace('\r\n', '\n'), b.replace('\r\n', '\n')
    if old is not None and path.startswith(SRC) and a.split('\n')[0] != b.split('\n')[0] and \
            ('flags:' in a.split('\n')[0] or 'flags:' in b.split('\n')[0]):
        out.append('the // flags: line changed')
    x, y = count(KEEP.findall(a)), count(KEEP.findall(b))
    if x != y and not (x - y == collections.Counter() and not any('flags:' in k or '@place' in k for k in y - x)):
        out.append('@place, flags, origin or licence lines changed: %s' % '; '.join(list((x - y) + (y - x))[:3])[:160])
    a, b = [re.sub(r'\\\n', '', t) for t in (a, b)]
    x, y = count(PRAGMA.findall(a)), count(PRAGMA.findall(b))
    seg = lambda c: {k: n for k, n in c.items() if 'code_seg' in k}
    if seg(x) != seg(y):
        out.append('code_seg pragmas changed: %s' % '; '.join(list((x - y) + (y - x))[:3])[:160])
    more = [k for k in y - x if 'code_seg' not in k and k not in shard.get('pragmas', ())]
    if more:
        out.append('new pragma: %s' % '; '.join(more)[:160])
    a, b = [cxx.Source(t).mask for t in (a, b)]
    for what, r in LIMIT.items():
        n, m = len(r.findall(a)), len(r.findall(b))
        if m > n:
            out.append('%s: %d, before %d' % (what, m, n))
    raw = lambda t: {(p or q).replace('\\', '/') for p, q in trees.INCLUDE.findall(t)}
    more = raw((new or b'').decode('latin-1').replace('\r\n', '\n')) - raw((old or b'').decode('latin-1').replace('\r\n', '\n')) - set(shard.get('includes', ()))
    if more:
        out.append('include not on the list: %s' % ' '.join(sorted(more))[:160])
    return out


MAX_SOURCES, MAX_NEW_HEADERS = 25, 1
HEADER = re.compile(re.escape(INC) + r'(?:models/)?[A-Za-z]\w*\.h\Z')
OWN_HEADERS = {INC + 'sc4_asm.h', INC + 'sc4_mmx.h'}               # how assembly is written: for the maintainers
STANDARD = ('algorithm bitset cctype cfloat climits cmath cstddef cstdio cstdlib cstring ctime deque exception fstream functional hash_map hash_set iomanip iosfwd '
            'iostream iterator limits list map memory new numeric queue set slist sstream stack stdexcept streambuf string typeinfo utility vector '
            'assert.h ctype.h float.h limits.h math.h memory.h stdarg.h stddef.h stdio.h stdlib.h string.h time.h').split()
RECORD = re.compile(r'names/records/\d{4}-\d\d/[\w.-]+\.jsonl\Z')
CODEGEN = re.compile(r'\bcodegen-only\b')
ELSEWHERE = [('submissions/', 'new matches and notes go into a pull request of their own'),
             ('names/', 'the integrator writes this file after registering the names; a contributor adds files to names/records/ only'),
             (INC, 'STLport and the headers for assembly are for the maintainers; a new header is a .h file in reconstruction/include/'),
             (SRC, 'only sources that exist already may change; new, moved and removed ones are for the integrator'),
             ('reconstruction/', 'name files, placement maps and build files are written by the integrator'), ('', 'not part of a clean-up pull request')]


def changes(ref, head):
    """[(status letter, path, old mode, new mode)] of a commit, or of the working tree when head is None (then without modes)"""
    if head:
        raw = trees.git('diff', '--raw', '--no-renames', '--no-abbrev', '-z', ref, head).decode('utf-8', 'replace').split('\0')
        rows = [(raw[i].split(), raw[i + 1]) for i in range(0, len(raw) - 1, 2)]
        return [(r[4], p, r[0].lstrip(':'), r[1]) for r, p in rows]
    raw = trees.git('diff', '--name-status', '--no-renames', '-z', ref).decode().split('\0')
    ch = [(raw[i], raw[i + 1], '', '') for i in range(0, len(raw) - 1, 2)]
    return ch + [('A', p, '', '') for p in trees.git('ls-files', '-o', '--exclude-standard', '-z').decode().split('\0') if p]


def fork_point(ref, head):
    """The commit a pull request starts from. ref: the branch it is for, or None: the main branch of the remote it has most in common with"""
    def base(r):
        return trees.git('merge-base', r, head or 'HEAD').decode().strip()
    if ref:
        return base(ref)
    rs = [r for r in trees.git('for-each-ref', '--format=%(refname)', 'refs/remotes').decode().split() if r.endswith('/main')] or ['refs/heads/main']
    return min((base(r) for r in rs), key=lambda b: int(trees.git('rev-list', '--count', '%s..%s' % (b, head or 'HEAD'))))


def behind(base, head):
    """(the commit where the branch left the newest main branch known here, commits between) if `base` is older than that, else None"""
    try:
        fork = fork_point(None, head)
    except trees.Fail:                                         # no main branch here
        return None
    n = int(trees.git('rev-list', '--count', '%s..%s' % (base, fork)))
    return (fork, n) if n and trees.git('merge-base', base, fork).decode().strip() == base else None


def contribution(ref, head, by, more=()):
    """(shard, [(path, why refused)]) of a contributor's clean-up: integrated sources, shared headers, one new header, statements about names by `by`.
    more: a shard of which only the reasons count (may_lose, accepted_rises, accepted), never its paths."""
    s, bad = {'files': [], 'headers': [], 'new': []}, []
    for c, p, _, _ in changes(ref, head):
        if c == 'M' and trees.is_source(p):
            s['files'].append(p)
        elif c in 'AM' and HEADER.match(p) and p not in OWN_HEADERS:
            s['headers' if c == 'M' else 'new'].append(p)
        elif c == 'A' and RECORD.match(p):
            s['new'].append(p)
            bad += record(p, trees.old_texts(head, [p])[p] if head else trees.new_text(p), by)
        else:
            bad.append((p, next(w for q, w in ELSEWHERE if p.startswith(q))))
    heads = [p for p in s['new'] if p.startswith(INC)]
    if len(heads) > MAX_NEW_HEADERS:
        bad += [(p, 'one new header per pull request') for p in heads[1:]]
    if len(s['files']) > MAX_SOURCES and not heads + s['headers']:
        bad.append(('%d sources' % len(s['files']), 'more than %d without a shared header that they are converted to: split it' % MAX_SOURCES))
    old, new = trees.old_texts(ref, s['files']), trees.old_texts(head, s['files']) if head else {p: trees.new_text(p) for p in s['files']}
    bad += [(p, 'a new codegen-only form') for p in s['files'] if len(CODEGEN.findall(new[p].decode('latin-1'))) > len(CODEGEN.findall(old[p].decode('latin-1')))]
    have = trees.git('ls-tree', '-r', '--name-only', head or ref, '--', INC).decode().splitlines() + heads
    s['includes'] = STANDARD + sorted(p[len(INC):] for p in have if HEADER.match(p) and p not in OWN_HEADERS)
    s.update({k: more[k] for k in ('may_lose', 'accepted_rises', 'accepted') if more and k in more})
    return s, bad


def record(path, data, by):
    """why a file of statements about names is refused: it has to be whole, and in the name of the author of the pull request"""
    from nameproof import records, sources
    size = {r['va']: (int(r['size'] or 0), r['region']) for r in sources.table('work/fndb.tsv')}
    bad = records.parse(data, records.Bodies(size), path.rsplit('/', 1)[-1], [by] if by else None)[1]
    return [(path, w) for w in bad]


def gate(ref, head, shard):
    """[(path, why refused)] of a commit `head`, or of the working tree when it is None. Nothing of the patch is run."""
    bad, files, add = [], set(shard['files']) | set(shard.get('headers', ())), set(shard.get('new', ()))
    good = []
    for s, p, m, n in changes(ref, head):
        if s == 'M' and p in files | add or s == 'A' and p in add:     # what the shard may add it may also change later
            if s == 'M' and m != n or n not in ('', '100644'):
                bad.append((p, 'file mode %s, before %s' % (n, m)))
            elif not head and os.path.islink(os.path.join(trees.ROOT, p)):
                bad.append((p, 'a link'))
            else:
                good.append(p)
        else:
            bad.append((p, {'M': 'not in the shard', 'A': 'new file, not allowed by the shard', 'D': 'removed'}.get(s, 'changed type')))
    old = trees.old_texts(ref, good)
    new = trees.old_texts(head, good) if head else {p: trees.new_text(p) for p in good}
    for p in good:
        bad += [(p, w) for w in content(p, old[p], new[p], shard)]
    return good, bad + [(p, 'NOT SCANNED, no other result about the file counts: %s' % w) for p, w in unread(new)]


def unread(texts):
    """[(path, why)] of the sources and headers, {path: bytes}, that the scanner cannot read to the end"""
    rows = [(p, cxx.Source(texts[p].decode('latin-1')).unread) for p in sorted(texts) if texts[p] is not None and p.startswith((SRC, INC))]
    return [x for x in rows if x[1]]


def taken(ref, head, paths, shard, jobs=2):
    """What the patch takes away (lost.scan), and names that leave the original ones. `paths`: the changed files, or None for all below src and include."""
    ch = trees.git('diff', '--name-only', '--no-renames', '-z', ref, *([head] if head else []), '--', SRC, INC).decode().split('\0')
    ch = {p for p in ch if p and (p.startswith(INC) or trees.is_source(p))}
    if not head:
        ch |= {p for s, p in trees.changed(ref) if p.startswith((SRC, INC))}
    use = sorted(ch if paths is None else ch & set(paths))
    old, new = trees.old_texts(ref, use), trees.old_texts(head, ch) if head else {p: trees.new_text(p) for p in ch}

    def everything():
        rest = []
        for base in (SRC, INC):
            for d, _, fs in os.walk(os.path.join(trees.ROOT, base)):
                rest += [os.path.join(d, f) for f in fs if f.lower().endswith(('.cpp', '.c', '.h', '.inl', '.cc')) and
                         os.path.relpath(os.path.join(d, f), trees.ROOT).replace(os.sep, '/') not in ch]
        c, a = lost.project(rest, jobs)
        for t in new.values():
            x, y = lost.words((t or b'').decode('latin-1').replace('\r\n', '\n'))
            c |= x
            a |= y
        k = set()
        for f in TABLES:
            k |= lost.words((trees.new_text(f) or b'').decode('latin-1'))[1]
        lists = trees.git('ls-tree', '-r', '--name-only', head or 'HEAD', '--', 'names').decode().split() + trees.git('ls-files', '-o', '--exclude-standard', '--', 'names').decode().split()
        for f in lists:                                        # what is written down below names/ is not lost
            k |= lost.words(((trees.old_texts(head, [f])[f] if head else trees.new_text(f)) or b'').decode('latin-1'))[1]
        return c, a, k

    def headers(texts, get):
        """{name in #include: text} of all project headers that these sources include, directly or not"""
        out, todo = {}, [t for t in texts.values() if t]
        while todo:
            want = {q.replace('\\', '/') for t in todo for q in cxx.INCLUDE.findall(t.decode('latin-1'))} - set(out)
            got = get(sorted(INC + n for n in want))
            out.update({n: got[INC + n] for n in want})
            todo = [got[INC + n] for n in want if got[INC + n]]
        return {n: t.decode('latin-1') for n, t in out.items() if t}
    heads = headers(new, lambda ps: trees.old_texts(head, ps) if head else {p: trees.new_text(p) for p in ps})
    d = lost.scan(old, new, set(shard.get('may_lose', ())), everything, heads, jobs, headers(old, lambda ps: trees.old_texts(ref, ps)))
    d['names'] = original.compare(original.rows(old, new))
    seen = {}

    def reader(ref, texts):
        def read(p):
            if (ref, p) not in seen:
                t = texts[p] if p in texts else None if p.startswith('..') else trees.old_texts(ref, [p])[p] if ref else trees.new_text(p)
                seen[ref, p] = None if t is None else t.decode('latin-1')
            return seen[ref, p]
        return read
    d['slots'] = vslots.scan(old, {p: new.get(p) for p in use}, reader(ref, old), reader(head, new), lambda: vslots.Program(trees.ROOT))
    return d


# --- issues per file

def counting():
    rs = rulefiles.load(struct_history.STORE)
    return {r.detector: (i, bool(r.gate)) for i, r in rs.items() if r.check == 'script'}


def issue_table(texts, headers_from, common, ledger):
    """({path: Counter(rule)}, issues, {(path, rule): Counter(quote)}) for the given {path: bytes}, as the linter counts; `common`: types
    that several files define. issues: rules that count and distinct quotes only, as in struct_history"""
    by, top = counting(), tempfile.mkdtemp(prefix='struct_')
    try:
        for p, t in dict(headers_from, **texts).items():
            d = os.path.join(top, *p.split('/'))
            os.makedirs(os.path.dirname(d), exist_ok=True)
            with open(d, 'wb') as f:
                f.write(t)
        index._start(top)
        out, issues, said = {}, 0, collections.defaultdict(collections.Counter)
        for p in texts:
            c, r = collections.Counter(), index.scan((p, ledger.get(p, [])))
            for _, _, _, d, q, n in r['hits']:
                if d in by:
                    said[p, by[d][0]][q] += n
                    c[by[d][0]] += n
                    issues += by[d][1]
            if 'private-type' in by and not r['third']:
                n = sum(1 for k, _, _, n, local in r['uses'] if k == 'fn' and local and n in common)
                c[by['private-type'][0]] += n
                issues += n * by['private-type'][1]
            out[p] = c
        return out, issues, said
    finally:
        shutil.rmtree(top, ignore_errors=True)


def before(quote, text):
    """the statement of the old file that has most in common with a new finding, '' if none has a longer name in common"""
    word = lambda s: {w for w in re.findall(r'\w+', s) if len(w) > 5}
    want, best = word(quote), (0, '')
    for s in re.split(r'[;{}]', cxx.clean((text or b'').decode('latin-1'))[0]) if want else ():
        n = 0 if re.match(r'\s*(?:extern|typedef)\b', s) else len(want & word(s))
        if n and (n, -len(s)) > (best[0], -len(best[1])):
            best = (n, s)
    return ' '.join(best[1].split())


def ratchet(ref, paths, shard):
    """([(path, rule, before, after, refused?, reason or None, [(new quote, the statement it was before)])] for what counts higher,
    {rule: (before, after)}, (issues before, after), [(path, why)] that the scanner cannot read) for the touched files. A person may accept a rise that comes from the linter
    seeing more in a better source: `accepted_rises` of the shard, [{file, rule, to, reason}]."""
    ix = index.Index(trees.ROOT)
    ix.refresh(jobs=2)
    n = collections.defaultdict(set)
    for name, p in ix.db.execute('select name,path from types'):
        n[name].add(p)
    ledger = ix.ledger()
    ix.db.close()
    heads = [p for p in trees.git('ls-tree', '-r', '--name-only', ref, '--', INC).decode().splitlines()]
    ho, hn = trees.old_texts(ref, heads), {}
    for d, _, fs in os.walk(os.path.join(trees.ROOT, INC)):
        for f in fs:
            p = os.path.relpath(os.path.join(d, f), trees.ROOT).replace(os.sep, '/')
            hn[p] = trees.new_text(p)
    old = {p: t for p, t in trees.old_texts(ref, paths).items() if t is not None}
    new = {p: trees.new_text(p) for p in paths if trees.new_text(p) is not None}
    # a type counts as shared property when it was so before the change or is now
    was = collections.defaultdict(set)
    for texts in (old, ho):
        for p, t in texts.items():
            for name in cxx.Source(t.decode('latin-1')).types:
                was[cxx.bare(name)].add(p)
    common = {k for k in set(n) | set(was) if len(n.get(k, set()) | was.get(k, set())) > 1}
    (a, i, qa), (b, j, qb) = issue_table(old, ho, common, ledger), issue_table(new, hn, common, ledger)
    gates = {i for i, g in counting().values() if g}
    fine = {(x['file'], x['rule']): x for x in shard.get('accepted_rises', ()) if str(x.get('reason', '')).strip()}
    allow, worse, total = shard.get('may_rise', {}), [], collections.defaultdict(lambda: [0, 0])
    for p in b:
        x = a.get(p, collections.Counter())
        for r in set(x) | set(b[p]):
            total[r][0] += x[r]
            total[r][1] += b[p][r]
            if b[p][r] > x[r] + (allow.get(r, 0) if isinstance(allow, dict) else 0):
                y = fine.get((p, r))
                why = y['reason'] if y and b[p][r] <= y.get('to', 0) else None
                more = [(q, before(q, old.get(p))) for q in (qb[p, r] - qa[p, r])][:3]
                worse.append((p, r, x[r], b[p][r], r in gates and not why, why, more))
    return worse, {r: tuple(v) for r, v in total.items()}, (i, j), unread(new)


# --- no function lost

def ledger_rows(text):
    d = collections.defaultdict(set)
    for l in text.splitlines():
        w = l.split()
        if len(w) > 4 and w[2] in ('text', 'rdata', 'data', 'bss', 'data1'):
            d['text' if w[2] == 'text' else 'data'].add((w[0], w[1]))
    return d


def ledger(ref):
    """{kind: (rows before, rows now, rows lost, rows new)} of the whole program"""
    p = 'reconstruction/decompiled.txt'
    a = ledger_rows(trees.old_texts(ref, [p])[p].decode('latin-1'))
    b = ledger_rows(trees.new_text(p).decode('latin-1'))
    return {k: (len(a[k]), len(b[k]), sorted(a[k] - b[k]), sorted(b[k] - a[k])) for k in ('text', 'data')}


# --- shards

def deal(types=(), rules=(), shards=3, size=40, skip=(), folder='', includes=(), files=()):
    """Disjoint shards of files that hold private copies of `types` or hits of `rules`, or are in `files`, with these findings; folders stay
    together where they fit."""
    ix = index.Index(trees.ROOT)
    ix.refresh(jobs=2)
    st = status.Status(ix, struct_history.STORE, rulefiles.load(struct_history.STORE), struct_history.config())
    hits = collections.defaultdict(list)
    for sid, h in st.hits.items():
        s = st.subjects[sid]
        if not s.third and s.path.startswith(SRC):
            for rule, quote, n, fid in h:
                if not st.script_state(fid):
                    hits[s.path].append((rule, sid, quote, n))
    want = set(rules)
    pick = {p for p, h in hits.items() if any(r in want for r, *_ in h)} if want else set()
    if types:
        third = {p for p, in ix.db.execute('select path from files where third=1')}
        marks = ','.join('?' * len(types))
        pick |= {p for p, in ix.db.execute('select distinct path from types where header=0 and name in (%s)' % marks, list(types))} - third
    ix.db.close()
    pick |= {p for p in files if os.path.isfile(os.path.join(trees.ROOT, p))}
    skip = {os.path.splitext(os.path.basename(x))[0].lower() for x in skip}
    pick = sorted(p for p in pick if p.startswith(SRC + folder) and os.path.splitext(os.path.basename(p))[0].lower() not in skip)
    by = collections.defaultdict(list)
    for p in pick:
        by[os.path.dirname(p)].append(p)
    out = [[] for _ in range(shards)]
    for d in sorted(by, key=lambda d: (-len(by[d]), d)):
        for i in range(0, len(by[d]), size):
            part = by[d][i:i + size]
            s = min(out, key=len)
            if len(s) + len(part) <= size:
                s += part
    head = trees.git('rev-parse', 'HEAD').decode().strip()
    assert len({p for s in out for p in s}) == sum(map(len, out))
    return [dict(shard=k + 1, base=head, types=list(types), rules=list(rules), files=sorted(s), headers=[], includes=list(includes),
                 may_rise={}, findings={p: sorted({(r, q, i) for r, i, q, _ in hits[p] if r in want or q in types}) for p in sorted(s)})
            for k, s in enumerate(out) if s], len(pick)


def write(shards, folder, name):
    os.makedirs(folder, exist_ok=True)
    for s in shards:
        p = os.path.join(folder, '%s_%d.json' % (name, s['shard']))
        if os.path.exists(p):
            raise trees.Fail('%s exists' % p)
        with open(p, 'w', newline='\n') as f:
            json.dump(s, f, indent=1)
        yield p
