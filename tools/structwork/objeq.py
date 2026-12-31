"""Do two objects of one source, compiled before and after an edit, give the linker the same thing?

Compared: every function placed by address, every section that is always linked (static data, initialisers), every COMDAT
the placement map uses, and everything these reach: code bytes, relocations, call targets, constants, vtables, EH tables.
A name may change only if it stays the name of the same address or of an equal section. Three answers:

    EQUAL      all of it was compared and agrees
    DIFFERENT  something was seen that differs
    UNDECIDED  nothing differs, but something could not be compared (it says what)

An error on the safe side is a wrong DIFFERENT or UNDECIDED. The full build stays the authority."""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import coff  # noqa: E402
import layout  # noqa: E402

TEXT = re.compile(r'\.text\$([0-9A-Fa-f]{8})\Z')
SUFFIX = re.compile(r'(?:_[0-9A-Fa-f]{8})+(?=@|$)')

# names our generators make out of an address
GIVEN = re.compile(r'(?:^|[?_@])(?:FUN|DAT|sub|SUB|LAB|PTR(?:_\w*?)??|dword|byte|flt|dbl|off|loc)_0*([0-9A-Fa-f]{6})(?![0-9A-Fa-f])')


def bare(name):
    """a linker name without the address suffixes of our generated type names"""
    return SUFFIX.sub('', name)


def alike(a, b):
    """the same name but for the suffixes of generated types and for `struct` or `class` before a type"""
    a, b = [re.sub(r'(?<![a-z0-9_])[UV](?=[A-Za-z_?])', 'V', bare(x)) for x in (a, b)]
    return a == b


INPUTS = ['symbols.txt', 'place/libs/externs.txt', 'place/libs/defined.txt', 'decompiled.txt', 'place/gamecopies.txt', 'place/drops.txt', 'place/hhdrops.txt']


class Names:
    """The address of every name the build knows, from the files registration writes."""

    def __init__(self, recon=layout.RECON):
        self.recon, self.at = recon, {}
        lines = self._lines
        for f in ('symbols.txt', 'place/libs/externs.txt'):
            for w in lines(f):
                if len(w) > 2 and re.match(r'[0-9A-F]{8}\Z', w[0]) and int(w[0], 16):
                    self.at.setdefault(w[2], int(w[0], 16))
        for w in lines('place/libs/defined.txt'):
            if len(w) == 2 and re.match(r'[0-9A-F]{8}\Z', w[0]):
                self.at.setdefault(w[1], int(w[0], 16))
        self.rows = collections.defaultdict(list)            # source -> [(address, name)] of its functions
        for w in lines('decompiled.txt'):
            if len(w) > 5 and w[3] == '#' and w[2] == 'text' and re.match(r'[0-9A-F]{8}\Z', w[0]):
                self.at.setdefault(w[4], int(w[0], 16))
                self.rows[w[-1]].append((int(w[0], 16), w[4]))
            elif len(w) > 4 and w[3] == '#' and w[2] == 'text':
                self.rows[w[-1]].append((int(w[0], 16), w[4]))
        self.game = {w[0]: int(w[1], 16) for w in lines('place/gamecopies.txt') if len(w) > 1 and w[0][0] != '#'}
        self.drops = {w[0] for f in ('place/drops.txt', 'place/hhdrops.txt') for w in lines(f) if w}

    def _lines(self, rel):
        try:
            with open(os.path.join(self.recon, *rel.split('/')), encoding='latin-1') as f:
                return [l.split() for l in f]
        except OSError:
            return []

    def rows_of(self, stem):
        return self._lines('place/src/%s.map' % stem)

    def map(self, stem):
        """the placement map of a source: ({section label: address}, {names dropped}, {name: alias})"""
        placed, dropped, alias = {}, set(), {}
        for w in self.rows_of(stem):
            if w[0] == 'S' and len(w) > 2:
                placed[w[1]] = int(w[2].rsplit('$', 1)[1], 16)
            elif w[0] == 'R':
                dropped.add(w[1])
            elif w[0] == 'N':
                alias[w[1]] = w[2]
        return placed, dropped, alias


def section_of(o, names, label):
    """the section a row of a placement map means, as section_of in reconstruction/tools/objplace.c finds it: by a symbol, or
    `.rdata~3`, the third section that has that name now. names: {section: its name}, changed by the rows before"""
    n, tilde, k = label.partition('~')
    if tilde and n:
        s = [s.index for s in o.sections if names[s.index] == n]
        return s[int(k) - 1] if k.isdigit() and 0 < int(k) <= len(s) else None
    return next((q.secnum for q in o.symbols.values() if q.name == label and q.secnum > 0), None)


def positions(rows, a, b, to):
    """Rows that name a section by its place, for a new object that has other sections: ({row number: (label, new label)}, [(row number, label)
    whose section is not found again]). rows: the words of the map; to: {section of the old object a: section of the new object b}"""
    A, B = [{s.index: s.name for s in o.sections} for o in (a, b)]
    to, new, lost = dict(to), {}, []

    def alike(i):
        """for a section nothing led to: the only one with the same contents that is not taken"""
        look = lambda o, s: (s.name, s.size, s.data, [(r[0], r[2], o.symbols[r[1]].name) for r in s.relocs])
        s = [t.index for t in b.sections if t.index not in to.values() and look(b, t) == look(a, a.sections[i - 1])]
        return s[0] if len(s) == 1 else None
    for i, w in enumerate(rows):
        if len(w) < 2 or w[0] not in ('S', 'R', 'K', 'L'):
            continue
        x = section_of(a, A, w[1])
        if x is None:
            continue
        y = to.get(x) or alike(x)
        if w[1][0] == '.':                                   # (a row L takes no number: it means the first)
            if y is None or w[0] == 'L' and section_of(b, B, w[1]) != y:
                lost.append((i, w[1]))
            elif section_of(b, B, w[1]) != y:
                same = [s.index for s in b.sections if B[s.index] == B[y]]
                new[i] = w[1], '%s~%d' % (B[y], same.index(y) + 1)
        if w[0] == 'S' and len(w) > 2:
            A[x] = w[2]
            if y:
                to[x], B[y] = y, w[2]
    return new, lost


class OldNames(Names):
    """The names of the commit the old objects are from. texts: {file below reconstruction/: its text there}, for the files that differ now."""

    def __init__(self, texts):
        self.texts = texts
        super().__init__()

    def _lines(self, rel):
        return [l.split() for l in self.texts[rel].splitlines()] if rel in self.texts else super()._lines(rel)


class Side:
    def __init__(self, path, names, stem, game):
        self.o, self.n, self.game = coff.Obj(path), names, game
        self.placed, self.dropped, self.alias = names.map(stem)

    def section(self, sym):
        return self.o.sections[sym.secnum - 1] if sym.secnum > 0 else None

    def by_name(self, name):
        name = self.alias.get(name, name)
        if self.game and name in self.n.game:
            return self.n.game[name]
        return self.n.at.get(name)

    def address(self, sym):
        """the address the build gives a symbol, or None"""
        s = self.section(sym)
        if s is None:
            return self.by_name(sym.name)
        m = TEXT.match(s.name)
        if m and s.comdat_sel != 2:
            return int(m.group(1), 16) + sym.value
        if s.label() in self.placed:
            return self.placed[s.label()] + sym.value
        if sym.name in self.dropped or sym.name in self.n.drops:
            return self.by_name(sym.name)
        return None


class Compare:
    def __init__(self, a, b, names, stem, game, before=None, loose=False):
        """before: the names for the old object where they are not those for the new one (a commit that has its tables changed already)"""
        self.a, self.b = Side(a, before or names, stem, game), Side(b, names, stem, game)
        self.diff, self.unsure, self.extra, self.ren = [], [], [], collections.defaultdict(set)
        self.note = []                                       # differences that change nothing
        self.bind, self.kind = {}, {}                        # new name -> address; name -> F (called) or D
        self.ab, self.ba, self.todo = {}, {}, []
        self.functions, self.told, self.unplaced = 0, set(), False
        self.names, self.stem = names, stem
        self.now = {s.name for s in self.b.o.symbols.values()}
        self.loose, self.taken = loose, {}                   # taken: inline copies to drop that got another name and other code
        self.run()
        if not loose and (self.diff or any(u.endswith('no address known') for u in self.unsure)):
            c = Compare(a, b, names, stem, game, before, True)
            if c.taken and not c.diff and not any(u.endswith('no address known') for u in c.unsure):
                self.__dict__ = c.__dict__
                self.unsure += ['%s is %s now, a copy with other code or one that was not here before; the build drops it for the one at %08X' % (x[:60], y[:60], p)
                                for x, (y, p) in self.taken.items()]

    @property
    def verdict(self):
        return 'DIFFERENT' if self.diff else 'UNDECIDED' if self.unsure else 'EQUAL'

    def pair(self, s, t, where):
        """s and t have to be the same section"""
        if s.index in self.ab or t.index in self.ba:
            if self.ab.get(s.index) != t.index:
                self.diff.append('%s: %s and %s are used as one and as two' % (where, s.label()[:60], t.label()[:60]))
            return
        self.ab[s.index], self.ba[t.index] = t.index, s.index
        self.todo.append((s, t, where))

    def compare(self, s, t, where):
        w = '%s (%s)' % (where, s.label()[:70]) if s.label() not in where else where
        if (s.kind, s.is_comdat, s.comdat_sel) != (t.kind, t.is_comdat, t.comdat_sel) or \
                not (s.comdat_sel == 2 or s.name == t.name):
            self.diff.append('%s: another kind of section, %s and %s' % (w, s.name, t.name))
            return
        if s.size != t.size:
            self.diff.append('%s: size %X, was %X' % (w, t.size, s.size))
            return
        if s.data != t.data:
            k = next((i for i, (x, y) in enumerate(zip(s.data, t.data)) if x != y), 0)
            self.diff.append('%s: other bytes from +%X' % (w, k))
            return
        if [(r[0], r[2]) for r in s.relocs] != [(r[0], r[2]) for r in t.relocs]:
            self.diff.append('%s: other relocations' % w)
            return
        x, y = [[(q.value, q.external, q.name) for q in z.symbols if q.external or z.is_code and q.type == 0x20] for z in (s, t)]
        if [q[:2] for q in x] != [q[:2] for q in y]:
            self.unsure.append('%s: defines %s, before %s' % (w, [q[2][:50] for q in y], [q[2][:50] for q in x]))
        else:
            for p, q in zip(x, y):
                if p[2] != q[2]:
                    self.rename(p[2], q[2])
                    va = self.a.address(next(z for z in s.symbols if z.name == p[2] and z.value == p[0]))
                    if p[1] and va:
                        self.name(q[2], va, w)
        # static data and handlers: their names hold the name of the function, and rows and maps know them by it
        x, y = [sorted((q for q in z.symbols if q.cls == 3 and not (z.is_code and q.type == 0x20)), key=lambda q: q.value) for z in (s, t)]
        if [q.value for q in x] != [q.value for q in y]:
            self.unsure.append('%s: static %s, before %s' % (w, [q.name[:50] for q in y], [q.name[:50] for q in x]))
        else:
            for p, q in zip(x, y):
                self.rename(p.name, q.name)
        for r, q in zip(s.relocs, t.relocs):
            y = self.b.o.symbols[q[1]]
            if y.external:
                self.kind[y.name] = 'F' if r[2] == coff.REL_REL32 else self.kind.get(y.name, 'D')
            self.target(self.a.o.symbols[r[1]], self.b.o.symbols[q[1]], '%s+%X' % (where.split('+')[0], r[0]))

    def rename(self, old, new):
        if old != new:
            self.ren[old].add(new)

    def name(self, new, va, where):
        """a name this file did not use before stands for address va: does everything else agree?"""
        at = self.names.at.get(new)
        m = GIVEN.search(new)
        if at and at != va or m and int(m.group(1), 16) != va:
            self.diff.append('%s: %s now names %08X, but it is %08X' % (where, new[:60], va, at or int(m.group(1), 16)))
        elif self.bind.setdefault(new, va) != va:
            self.diff.append('%s: %s stands for %08X and %08X' % (where, new[:60], self.bind[new], va))

    def moved(self, x, y):
        """a name both objects ask for that has another address in the tables now than before"""
        if x.name != y.name or self.a.n is self.b.n or self.a.section(x) or self.b.section(y):
            return False
        p, q = self.a.by_name(x.name), self.b.by_name(y.name)
        return bool(p and q) and p != q

    def registered(self):
        """Drop the renames the tables have already: `b` has the address now that `a` had before, and `a` has another one. To rename once
        more would undo it (two names that change places)."""
        was, now = self.a.n.at, self.b.n.at
        for a in list(self.ren):
            if a in was and a in now and was[a] != now[a]:
                self.ren[a] = {b for b in self.ren[a] if now.get(b) != was[a]}
                if not self.ren[a]:
                    del self.ren[a]

    def same_callee(self, x, y):
        """in code that is not linked: does symbol y of the new object stand for what x stood for?"""
        if self.moved(x, y):
            return False
        if x.name == y.name or bare(x.name) == bare(y.name) and x.name not in self.now or y.name in self.ren.get(x.name, ()):
            return True
        p, q = self.a.address(x), self.b.address(y) or self.bind.get(y.name)
        return bool(p) and p == q

    def slots(self, s, t):
        """what stands where in two vtables"""
        x, y = [{r[0] // 4: o.o.symbols[r[1]] for r in z.relocs} for z, o in ((s, self.a), (t, self.b))]
        far = sorted(i for i in set(x) | set(y) if i not in x or i not in y or not self.same_callee(x[i], y[i]))
        out = ['slot %d %s, before %s' % (i, y[i].name[:80] if i in y else 'nothing', x[i].name[:80] if i in x else 'nothing') for i in far[:12]]
        size = ['%d slots, before %d' % (len(y), len(x))] * (len(x) != len(y))
        return '; '.join(size + out) + (' ... %d slots in all' % len(far) if len(far) > 12 else '')

    def target(self, x, y, where):
        s, t = self.a.section(x), self.b.section(y)
        if x.weak_default is not None or y.weak_default is not None:
            if x.weak_default is None or y.weak_default is None:
                self.unsure.append('%s: weak reference %s, before %s' % (where, y.name[:60], x.name[:60]))
                return
            self.rename(x.name, y.name)
            self.target(self.a.o.symbols[x.weak_default], self.b.o.symbols[y.weak_default], where)
            return
        if self.loose and t and t.comdat_sel == 2 and x.name != y.name and alike(x.name, y.name) and not x.value and not y.value:
            p = self.a.by_name(x.name) if not s or x.name in self.a.dropped | self.a.n.drops else None
            if p:                                            # registered under its new name it goes, like the old one
                self.taken[x.name] = y.name, p
                self.name(y.name, p, where)
                self.rename(x.name, y.name)
                return
        if s and t:
            if s.is_meta or t.is_meta:
                self.unsure.append('%s: refers to %s' % (where, t.name))
                return
            # a copy the build throws away: only the address behind the name counts
            if x.name in self.a.dropped | self.a.n.drops and y.name in self.b.dropped | self.b.n.drops:
                p, q = self.a.by_name(x.name), self.b.by_name(y.name)
                if p and p == q and x.value == y.value == 0:
                    self.rename(x.name, y.name)
                    return
            if x.value != y.value:
                self.diff.append('%s: %s+%X, before %s+%X' % (where, t.label()[:50], y.value, s.label()[:50], x.value))
                return
            self.pair(s, t, where)
            return
        if self.moved(x, y):
            self.diff.append('%s: %s was %08X, is %08X now' % (where, x.name[:60], self.a.by_name(x.name), self.b.by_name(y.name)))
            return
        if x.name == y.name and not s and not t:
            return
        p, q = self.a.address(x), self.b.address(y)
        if p and q:
            if p != q:
                self.diff.append('%s: %s at %08X, before %s at %08X' % (where, y.name[:60], q, x.name[:60], p))
            else:
                self.rename(x.name, y.name)
        elif p and not t:                                    # a name nobody has bound yet
            self.name(y.name, p - x.value, where)
            self.rename(x.name, y.name)
        else:
            self.unsure.append('%s: %s%s, before %s%s, no address known' % (
                where, y.name[:60], ' (defined here)' if t else '', x.name[:60], ' (defined there)' if s else ''))

    def whole(self, side):
        """everything of an object except debug information, in no order and without the numbers of the compiler's labels"""
        o = side.o

        def to(q):
            s = side.section(q)
            return (s.label(), q.value) if s else (q.name, q.value)
        names = lambda s: sorted((q.name, q.value, q.cls) for q in s.symbols)
        return (sorted((s.name, s.label(), s.chars, s.size, s.data, s.comdat_sel or 0, names(s), [(r[0], r[2]) + to(o.symbols[r[1]]) for r in s.relocs])
                       for s in o.sections if not s.is_meta), sorted((q.name, q.value, q.cls) for q in o.symbols.values() if q.secnum <= 0 and q.name[:1] != '@' and q.cls != 103))

    def drain(self):
        while True:
            while self.todo:
                self.compare(*self.todo.pop())
            # what is linked because the section it belongs to is (initialisers, EH tables)
            A, B = [collections.defaultdict(list) for _ in 'ab']
            for o, d, m in ((self.a.o, A, None), (self.b.o, B, self.ba)):
                for s in o.sections:
                    if s.comdat_sel == 5 and s.assoc and not s.is_meta and not s.name.startswith('.debug'):
                        if s.assoc in (self.ab if m is None else self.ba):
                            d[s.assoc if m is None else m[s.assoc], s.name].append(s)
            for k in set(A) | set(B):
                x, y = A.get(k, []), B.get(k, [])
                if len(x) != len(y):
                    if k not in self.told:
                        self.told.add(k)
                        self.diff.append('%s: %d %s sections, before %d' % (self.a.o.sections[k[0] - 1].label()[:60], len(y), k[1], len(x)))
                    continue
                for s, t in zip(x, y):
                    if s.index not in self.ab and t.index not in self.ba:
                        self.pair(s, t, k[1])
            if not self.todo:
                return

    def run(self):
        a, b = self.a.o, self.b.o

        def fixed(o):
            d = collections.defaultdict(list)
            for s in o.sections:
                if not s.is_meta and s.size and not s.is_comdat:
                    d[s.name].append(s)
            return d
        A, B = fixed(a), fixed(b)
        for n in A:
            m = TEXT.match(n)
            self.functions += bool(m)
            if len(A[n]) != len(B.get(n, ())):
                self.diff.append('%s %s' % ('LOST function' if m else 'LOST section', n) if n not in B else
                                 '%s: %d sections, before %d' % (n, len(B[n]), len(A[n])))
                continue
            for s, t in zip(A[n], B[n]):
                self.pair(s, t, m.group(1) if m else n)
        for n in B:
            if n not in A:
                self.diff.append('EXTRA %s' % n)
        self.drain()
        # COMDATs the map places that nothing above reached, then those that are not select-any
        rows = self.a.n.rows
        path = next((p for p in rows if os.path.splitext(p.rsplit('/', 1)[-1])[0] == self.stem), None)
        own = {n for _, n in rows.get(path, ())}
        labels = collections.defaultdict(list)
        for t in b.sections:
            if t.is_comdat and not t.is_meta:
                labels[t.label()].append(t)
        for s in a.sections:
            if s.is_comdat and not s.is_meta and s.index not in self.ab and s.size and \
                    (s.label() in self.a.placed or s.comdat_sel not in (2, 5) or TEXT.match(s.name) and s.label() in own):
                free = [t for t in labels.get(s.label(), ()) if t.index not in self.ba]
                if not free:
                    free = [t for n in labels if bare(n) == bare(s.label()) for t in labels[n] if t.index not in self.ba]
                if len(free) != 1 and s.label() != s.name:
                    self.diff.append('LOST placed %s' % s.label()[:90])
                elif free:
                    self.functions += s.is_code                # (a file of templates or inline functions has only such)
                    self.pair(s, free[0], s.label()[:60])
                    self.drain()
        have, names = {int(TEXT.match(n).group(1), 16) for n in A if TEXT.match(n)}, set()
        for s in a.sections:
            if s.index in self.ab and s.is_code:
                have.add(self.a.placed.get(s.label()))
                names |= {q.name for q in s.symbols}
        for va, n in rows.get(path, ()):
            if va not in have and n not in names:
                self.unsure.append('%08X %s is in decompiled.txt but was not found in the old object' % (va, n[:60]))
        # nothing that is always linked, no function in decompiled.txt, nothing in the map: other sources supply what it has
        self.unplaced = not (self.functions or self.ab or rows.get(path) or self.a.placed)
        if not self.functions and not rows.get(path):
            if self.whole(self.a) == self.whole(self.b):
                self.note.append('no function of it is linked; the whole object is the same')
            else:
                self.unsure.append('no function to compare')
        self.rows, lost = positions(self.names.rows_of(self.stem), a, b, self.ab)
        self.unsure += ['cannot tell which section the row %s of the placement map means now' % l for _, l in lost]
        x, y = [sorted(w for s in o.sections if s.name == '.drectve' for w in s.data.decode('latin-1').split()) for o in (a, b)]
        lib = set(x) ^ set(y)
        x, y = [[w for w in z if not re.match(r'(?i)[-/]defaultlib:', w)] for z in (x, y)]
        if x == y and lib:                                   # build.bat links with /NODEFAULTLIB
            self.note.append('other /DEFAULTLIB directives, which the link ignores: %s' % ' '.join(sorted(lib))[:120])
        if x != y:
            self.diff.append('other linker directives: %s' % ' '.join(sorted(set(x) ^ set(y)))[:120])
        # what is left is not linked, or the build drops it for the original's copy: a change there shows in no byte
        def text(s):
            return s.size, s.data, [(r[0], r[2]) for r in s.relocs]
        rest = lambda o, done: [s for s in o.sections if s.is_comdat and not s.is_meta and s.size and s.comdat_sel == 2 and s.index not in done]
        left, some = rest(a, self.ab), rest(b, self.ba)
        now, was = {t.label() for t in some}, {s.label(): s for s in left}
        free = collections.defaultdict(list)                 # by the name without address: instances of one template can share it
        for s in left:
            if s.label() not in now:
                free[bare(s.label())].append(s)
        same = lambda s, t: text(s) == text(t) and all(self.same_callee(a.symbols[r[1]], b.symbols[q[1]]) for r, q in zip(s.relocs, t.relocs))
        for t in some:
            s, l = was.get(t.label()), free[bare(t.label())]
            if s is None and l:
                s = next((x for x in l if same(x, t)), l[0])
                l.remove(s)
            if s is None:
                self.extra.append(t.label())
            elif text(s) != text(t) or not all(self.same_callee(a.symbols[r[1]], b.symbols[q[1]]) for r, q in zip(s.relocs, t.relocs)):
                if t.label().startswith('??_7'):
                    self.unsure.append('vtable %s has other slots than before; nothing linked uses this copy: %s' % (t.label()[4:60], self.slots(s, t)))
                else:
                    self.unsure.append('the code of %s changed; the build does not use this copy, so nothing proves it' % t.label()[:70])
        had = {s.name for s in a.symbols.values() if s.external}
        # names that are new for an address, but not new in this file (a move the tables have already is no surprise)
        self.had = sorted(n for n in self.bind if n in had and self.a.n.at.get(n) == self.b.n.at.get(n))
        self.registered()
        self.undefined = sorted({s.name for s in b.symbols.values() if s.external and s.secnum == 0 and not s.value})
        # names the linker has to find that the old object did not ask for
        was = {s.name for s in a.symbols.values() if s.external and s.secnum == 0 and not s.value}
        self.unbound = {}                                    # name no file knows -> the address it has to have
        for n in self.undefined:
            if n not in was and not self.b.by_name(n):
                if n in self.bind:
                    self.unbound[n] = self.bind[n]
                else:
                    self.unsure.append('asks the linker for %s, which no name file knows and nothing linked uses' % n[:90])
        self.static = sorted({q.name for t in b.sections for q in t.symbols if not q.external})
        self.weak = sorted({q.name for q in b.symbols.values() if q.weak_default is not None})
        self.asks = self.asked()
        self.defined = sorted({s.name for t in b.sections for s in t.symbols if s.external})
        self.was_defined = sorted({s.name for t in a.sections for s in t.symbols if s.external})

    def asked(self):
        """the external names that what the build keeps of the new object refers to: each needs an address after registration (register.plan).
        Kept are the sections outside COMDATs, the placed copies and what belongs to them; `.CRT$XC*` and the rows R go"""
        a, b, out = self.a.o, self.b.o, set()
        names, gone = {s.index: s.name for s in a.sections}, set()
        for w in self.a.n.rows_of(self.stem):
            if len(w) > 1 and w[0] in ('R', 'S'):
                x = section_of(a, names, w[1])
                if x and w[0] == 'R':
                    gone.add(self.ab.get(x))
                elif x and len(w) > 2:
                    names[x] = w[2]
        kept = set()
        for t in b.sections:
            s = self.ba.get(t.index)
            if t.is_meta or t.index in gone or t.name.startswith('.CRT$XC'):
                continue
            if not t.is_comdat or s and '$' in names[s] and names[s] != a.sections[s - 1].name or TEXT.match(t.name) and t.comdat_sel != 2:
                kept.add(t.index)
        for t in b.sections:
            if t.index in kept or t.comdat_sel == 5 and t.assoc in kept and t.index not in gone and not t.is_meta and not t.name.startswith('.CRT$XC'):
                for r in t.relocs:
                    q = b.symbols[r[1]]
                    if q.external and q.weak_default is None and not (q.secnum > 0 and (q.secnum in kept or not b.sections[q.secnum - 1].is_comdat)):
                        out.add(q.name)
        return sorted(out)


_names = _before = None


def start(texts):
    """(for a pool) load the names; texts: see OldNames, empty when no table differs"""
    global _names, _before
    _names = Names()
    _before = OldNames(texts) if texts else None


def job(args):
    """(for a pool) one source: (path, old object, new object, game code?) -> plain dict"""
    global _names
    if _names is None:
        _names = Names()
    path, a, b, game = args
    try:
        c = Compare(a, b, _names, os.path.splitext(os.path.basename(path))[0], game, _before)
    except Exception as e:                                   # never let a reading error pass as equal
        return dict(path=path, verdict='UNDECIDED', diff=[], unsure=['cannot read the objects: %r' % e], extra=[], ren={},
                    bind={}, kind={}, static=[], weak=[], functions=0, unbound={}, undefined=[], defined=[], was_defined=[])
    return dict(path=path, verdict=c.verdict, diff=c.diff, unsure=c.unsure, note=c.note, extra=c.extra, asks=c.asks, functions=c.functions, unplaced=c.unplaced,
                ren={k: sorted(v) for k, v in c.ren.items()}, bind=c.bind, kind=c.kind, static=c.static, weak=c.weak, undefined=c.undefined, defined=c.defined, had=c.had, unbound=c.unbound,
                was_defined=c.was_defined, rows=c.rows)
