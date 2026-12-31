"""Tests of the patch gate and the ledger check (tools/structwork). `python tests/test_struct_work.py`
The object check is tested by tests/struct_objects.py, which needs the build container."""
import contextlib
import io
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import types
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'tools'))
import coff  # noqa: E402
import struct_work  # noqa: E402
from structnotes import cxx  # noqa: E402
from structwork import gate, lost, objeq, original, register, results, trees, vslots  # noqa: E402

P = 'reconstruction/src/game/cFoo/Foo.cpp'
OLD = ('// flags: o1\n#include "gzcom.h"\n#pragma intrinsic(memcpy)\nstruct T { int a; };\n#pragma code_seg(".text$00401000")\n'
       'int F(T *t)\n{\n\treturn t->a;\n}\n#pragma code_seg()\n// @place 00402000 ?G@@YAXXZ\n')


class Content(unittest.TestCase):
    def refused(self, new, word, old=OLD, shard=None):
        got = gate.content(P, old.encode(), new.encode('latin-1'), shard or {})
        self.assertTrue(any(word in g for g in got), (word, got))

    def test_good(self):
        for new in (OLD.replace('return t->a;', 'return t->a + 1;'), OLD.replace('struct T { int a; };\n', ''),
                    OLD.replace('F(', 'Get('), OLD + '// volatile and __asm in a comment\n'):
            self.assertEqual(gate.content(P, OLD.encode(), new.encode(), {}), [])
        self.assertEqual(gate.content(P, OLD.encode(), OLD.replace('gzcom.h"', 'gzcom.h"\n#include "cRZRect.h"').encode(),
                                      {'includes': ['cRZRect.h']}), [])

    def test_refused(self):
        body = lambda s: OLD.replace('\treturn', '\t%s\n\treturn' % s)
        top = lambda s: OLD.replace('struct T', '%s\nstruct T' % s)
        self.refused(OLD.replace('flags: o1', 'flags: o1 eh'), 'flags')
        self.refused(OLD[OLD.index('\n') + 1:], 'flags')
        self.refused(body('__asm nop'), 'assembly')
        self.refused(body('__as\\\nm nop'), 'assembly')
        self.refused(body('_emit 0x90'), 'assembly')
        self.refused(body('volatile int x;'), 'volatile')
        self.refused(body('vola\\\ntile int x;'), 'volatile')
        self.refused(top('#define V(a) vola##a'), 'pasting')
        self.refused(top('#pragma comment(linker, "/x")'), 'pragma')
        self.refused(top('# \\\npragma optimize("", off)'), 'pragma')
        self.refused(top('??=pragma optimize("", off)'), 'trigraph')
        self.refused(top('#include "../../../x.h"'), 'include')
        self.refused(top('#include <windows.h>'), 'include')
        self.refused(top('#import "x.tlb"'), '#import')
        self.refused(top('#define _STLP_NO_EXCEPTIONS'), 'STLport')
        self.refused(top('#undef SC4_SUPPORTS_MMX'), 'reserved')
        self.refused(top('#define private public'), 'reserved')
        self.refused(top('#define H <x.h>\n#include H'), 'macro in #include')
        self.refused(body('__declspec(noinline) int g();'), '__declspec')
        self.refused(OLD.replace('00401000', '00401010'), 'code_seg')
        self.refused(OLD.replace('#pragma code_seg()\n', ''), 'code_seg')
        self.refused(OLD.replace('// @place', '//'), '@place')
        self.refused(OLD + '// @place 00403000 ?H@@YAXXZ\n', '@place')
        self.refused(OLD.replace('\n', '\r\n'), 'line endings')
        self.refused(OLD.replace('return', 'return\r', 1), 'line endings')
        self.refused(OLD.replace('\n', '\r\n').replace('return t->a;\r\n', 'return t->a;\n'), 'line endings', OLD.replace('\n', '\r\n'))
        self.refused(body('// \xe9'), 'ASCII')
        self.assertEqual(gate.content('docs/a.md', b'a\n', b'## b volatile __asm\n', {}), [])
        self.assertTrue(gate.content('docs/a.md', b'a\n', b'b\r\n', {}))
        self.refused(OLD, 'origin', '// origin: zlib 1.1.3\n' + OLD)


class Patch(unittest.TestCase):
    def setUp(self):
        self.root, self.was = tempfile.mkdtemp(prefix='struct_'), trees.ROOT
        trees.ROOT = self.root
        self.git('init', '-q')
        for k, v in (('user.name', 'x'), ('user.email', 'x@localhost'), ('core.autocrlf', 'false')):
            self.git('config', k, v)
        self.write(P, OLD)
        self.write('reconstruction/symbols.txt', 'x\n')
        self.base = self.commit()

    def tearDown(self):
        trees.ROOT = self.was
        shutil.rmtree(self.root, ignore_errors=True)

    def git(self, *a):
        return subprocess.run(['git', '-C', self.root] + list(a), capture_output=True, check=True).stdout.decode().strip()

    def write(self, p, t):
        os.makedirs(os.path.dirname(os.path.join(self.root, p)), exist_ok=True)
        with open(os.path.join(self.root, p), 'w', newline='') as f:
            f.write(t)

    def commit(self):
        self.git('add', '-A')
        self.git('commit', '-qm', 'x')
        return self.git('rev-parse', 'HEAD')

    def test_paths(self):
        shard = {'files': [P]}
        self.write(P, OLD.replace('->a;', '->a + 1;'))
        self.assertEqual(gate.gate(self.base, None, shard), ([P], []))
        self.assertEqual(gate.gate(self.base, self.commit(), shard), ([P], []))
        self.assertEqual(gate.gate(self.base, None, {'files': []})[1], [(P, 'not in the shard')])
        self.write('reconstruction/symbols.txt', 'y\n')
        self.write('reconstruction/src/game/cFoo/New.cpp', 'int x;\n')
        for head in (None, self.commit()):
            self.assertEqual({w for _, w in gate.gate(self.base, head, shard)[1]},
                             {'not in the shard', 'new file, not allowed by the shard'})
        os.remove(os.path.join(self.root, P))
        self.assertIn((P, 'removed'), gate.gate(self.base, self.commit(), shard)[1])

    def test_contribution(self):
        head, new = 'reconstruction/include/cBar.h', 'reconstruction/include/cNew.h'
        self.write(head, 'struct cBar { int a; };\n')
        self.base = self.commit()
        ask = lambda head=None, by='me', more=(): gate.contribution(self.base, head, by, more)
        self.write(P, OLD.replace('#include "gzcom.h"\n', '#include "gzcom.h"\n#include "cBar.h"\n#include "cNew.h"\n#include <vector>\n'))
        self.write(head, 'struct cBar { int b; };\n')
        self.write(new, 'struct cNew { int a; };\n')
        for at in (None, self.commit()):                       # in the working tree and as a commit
            s, bad = ask(at, more={'files': ['tools/x.py'], 'includes': ['windows.h'], 'may_lose': ['T']})
            self.assertEqual((s['files'], s['headers'], s['new'], bad), ([P], [head], [new], []))
            self.assertEqual((s['may_lose'], 'windows.h' in s['includes']), (['T'], False))       # reasons count, paths and includes do not
            self.assertEqual(gate.gate(self.base, at, s)[1], [])
        self.write(P, OLD.replace('return t->a;', 'return t->a;   // codegen-only: x'))
        self.assertEqual(ask()[1], [(P, 'a new codegen-only form')])

    def test_contribution_refused(self):
        bad = ['reconstruction/symbols.txt', 'reconstruction/src/game/cFoo/New.cpp', 'reconstruction/include/stl/a.h', 'reconstruction/include/sc4_asm.h', 'names/chosen.tsv',
               'submissions/match/00401000.cpp', 'tools/x.py', 'tests/x.py', 'docs/x.md', 'work/x.txt', 'structural/x.toml', 'reconstruction/place/src/Foo.map', 'README.md', 'reconstruction/include/a b.h']
        for p in bad:
            self.write(p, 'y\n')
        os.remove(os.path.join(self.root, P))
        for at in (None, self.commit()):
            self.assertEqual(sorted(p for p, _ in gate.contribution(self.base, at, 'me')[1]), sorted(bad + [P]))
        self.assertIn('own', dict(gate.contribution(self.base, at, 'me')[1])['submissions/match/00401000.cpp'])

    def test_contribution_size(self):
        many = [P.replace('Foo.cpp', 'F%d.cpp' % i) for i in range(gate.MAX_SOURCES + 1)]
        for p in many:
            self.write(p, OLD)
        self.base = self.commit()
        for p in many:
            self.write(p, OLD.replace('F(', 'Get('))
        self.assertIn('split it', gate.contribution(self.base, None, 'me')[1][0][1])
        self.write('reconstruction/include/cOne.h', 'int a;\n')
        self.assertEqual(gate.contribution(self.base, None, 'me')[1], [])
        self.write('reconstruction/include/cTwo.h', 'int a;\n')
        self.assertEqual(gate.contribution(self.base, None, 'me')[1], [('reconstruction/include/cTwo.h', 'one new header per pull request')])

    def test_where_the_branch_left_main(self):
        self.git('update-ref', 'refs/remotes/origin/main', self.base)
        self.git('checkout', '-qb', 'mine')
        self.write(P, OLD.replace('F(', 'Get('))
        mine = self.commit()
        self.git('checkout', '-qb', 'later', self.base)
        self.write('tools/x.py', 'x\n')
        self.git('update-ref', 'refs/remotes/upstream/main', self.commit())
        for ref in (None, 'refs/remotes/upstream/main'):       # main has moved on: what others did there is not part of the pull request
            self.assertEqual(gate.fork_point(ref, mine), self.base)
        self.assertEqual(gate.contribution(self.base, mine, '')[0]['files'], [P])

    def test_statements_about_names(self):
        from nameproof import records
        line = b'{"op":"retract","at":"aaaaaaaaaaaa:2","why":"wrong"}\n'
        data = b'{"kind":"batch","v":1,"by":"me","on":"2026-12-30","reader":"person"}\n' + line
        p = 'names/records/2026-12/me-%s.jsonl' % records.hashlib.sha256(data).hexdigest()[:12]
        self.write(p, data.decode())
        self.assertEqual(gate.contribution(self.base, None, 'me')[1], [])
        self.assertIn('somebody else', gate.contribution(self.base, None, 'you')[1][0][1])
        self.write(p, data.decode() + line.decode())
        self.assertTrue(gate.contribution(self.base, None, 'me')[1])

    def test_new_header_may_change_later(self):
        h = 'reconstruction/include/cBar.h'
        shard = {'files': [], 'new': [h]}
        self.write(h, 'struct cBar { int a; };\n')
        self.assertEqual(gate.gate(self.base, None, shard), ([h], []))
        self.base = self.commit()
        self.write(h, 'struct cBar { int b; };\n')
        self.assertEqual(gate.gate(self.base, None, shard), ([h], []))

    def test_files_of_an_earlier_commit(self):
        self.write(P, OLD.replace('->a;', '->a + 1;'))
        new, p = self.commit(), os.path.join(self.root, P)
        with self.assertRaisesRegex(trees.Fail, '--base'):
            trees.scope(new, [p])
        other = P.replace('Foo.cpp', 'Other.cpp')
        self.write(other, 'int x;\n')
        self.assertEqual(trees.scope(new, [p, os.path.join(self.root, other)])[1], [other])
        with self.assertRaisesRegex(trees.Fail, 'no such file'):
            trees.scope(new, [os.path.join(self.root, 'x.cpp')])

    def test_result_is_used_again_only_for_the_same_inputs(self):
        self.write('reconstruction/include/a.h', 'int a;\n')
        self.base = self.commit()
        self.write(P, OLD.replace('->a;', '->a + 1;'))
        runs, real = [], (trees.compare, trees.subprocess.run, trees.layout.BUILDROOT)
        image = [b'sha256:1']

        def run(cmd, **k):
            return subprocess.CompletedProcess(cmd, 0 if image[0] else 1, image[0], b'') if cmd[0] == 'docker' else real[1](cmd, **k)
        trees.compare = lambda *a: runs.append(1) or ([('M', P)], [{'path': P, 'verdict': 'EQUAL'}])
        trees.subprocess = types.SimpleNamespace(run=run)
        trees.layout.BUILDROOT = os.path.join(self.root, 'buildroot')
        try:
            def again():
                n = len(runs)
                self.assertEqual(trees.check(self.base, proof='use')[1], [{'path': P, 'verdict': 'EQUAL'}])
                return len(runs) == n
            trees.check(self.base, proof='keep')
            self.assertTrue(again())
            for p in ('reconstruction/include/a.h', 'reconstruction/symbols.txt', 'reconstruction/place/src/Foo.map', 'reconstruction/flags.rsp',
                      'buildroot/ThirdParty/VC/cl.exe', 'buildroot/ThirdParty/VC6PP/BIN/C2.DLL', 'tools/coff.py', P):
                self.write(p, 'changed\n')
                self.assertFalse(again(), p)
                trees.check(self.base, proof='keep')
                self.assertTrue(again(), p)
            image[0] = b'sha256:2'
            self.assertFalse(again())
            image[0] = b''                                     # cannot be told: never used again
            trees.check(self.base, proof='keep')
            self.assertFalse(again())
        finally:
            trees.compare, trees.layout.BUILDROOT, trees.subprocess = real[0], real[2], subprocess

    def test_rise_accepted_with_a_reason(self):
        self.write('reconstruction/decompiled.txt', '00401000 10 text  # ?f@@YAXPAH@Z  src/game/cFoo/Foo.cpp\n')
        f = '#pragma code_seg(".text$00401000")\nvoid f(int *a) { %s = &PTR_FUN_00abcb60; }\n'
        self.write(P, f % '*a')
        self.base = self.commit()
        self.write(P, f % 'vtable')
        rise = {'file': P, 'rule': 'obj-vtable-store', 'to': 1, 'reason': 'the store was there before'}
        for shard, refused, why in (({}, True, None), ({'accepted_rises': [rise]}, False, rise['reason']), ({'accepted_rises': [dict(rise, reason=' ')]}, True, None),
                                    ({'accepted_rises': [dict(rise, to=0)]}, True, None), ({'accepted_rises': [dict(rise, rule='cast')]}, True, None)):
            w, = [w for w in gate.ratchet(self.base, [P], shard)[0] if w[1] == 'obj-vtable-store']
            self.assertEqual(w[2:6], (0, 1, refused, why))
            self.assertEqual(w[6], [('vtable = &PTR_FUN_00abcb60', '*a = &PTR_FUN_00abcb60')])

    def test_not_scanned(self):
        self.write('.git/info/exclude', '.local/\n')             # as in the real repository: the index and the reports
        self.write('reconstruction/decompiled.txt', '00401000 10 text  # ?F@@YAHPAUT@@@Z  src/game/cFoo/Foo.cpp\n')
        self.base = self.commit()
        self.write(P, OLD + '#define HEAD(n) int n() {\nHEAD(f)\n    return 1;\n}\n')
        self.assertEqual([p for p, _ in gate.ratchet(self.base, [P], {})[3]], [P])
        for head in (None, self.commit()):
            self.assertIn('NOT SCANNED', dict(gate.gate(self.base, head, {'files': [P]})[1])[P])
        code, text = self.run_main('gate', '--pr', '--base', self.base)
        self.assertEqual((code, text.splitlines()[-1][:8]), (1, 'NOT GOOD'))
        self.assertIn('1 refusals', text)
        code, text = self.run_main('verify', '--pr', '--base', self.base)
        self.assertEqual(code, 1)
        self.assertRegex(text, 'objects: not compared, this comes first: .*NOT SCANNED')

    def run_main(self, *args):
        with contextlib.redirect_stdout(io.StringIO()) as f:
            code = struct_work.main(list(args))
        return code, f.getvalue()

    def test_base_behind_main(self):
        self.write('tools/x.py', 'x\n')
        later = self.commit()
        self.git('update-ref', 'refs/remotes/origin/main', later)
        self.assertIsNone(gate.behind(later, None))
        self.assertEqual(gate.behind(self.base, None), (later, 1))
        self.write(P, OLD.replace('F(', 'Get('))
        code, text = self.run_main('gate', '--pr', '--base', self.base)
        self.assertEqual(code, 1)
        self.assertTrue(text.startswith('BASE TOO OLD: %s is 1 commits behind %s' % (self.base[:9], later[:9])), text)
        self.assertNotIn('TOO OLD', self.run_main('gate', '--pr')[1])
        self.write('tools/x.py', 'y\n')
        self.assertIn('git fetch', self.run_main('gate', '--pr')[1].splitlines()[0])

    def test_sample(self):
        h, folders = 'reconstruction/include/a.h', ('game', 'o1', 'vc6pp')
        fs = ['reconstruction/src/%s/cFoo/F%d_%s.cpp' % (s, i, s) for s in folders for i in range(10)]
        for f in fs:
            self.write(f, '#include "a.h"\n')
        self.write(h, 'int a;\n')
        self.base = self.commit()
        self.write(h, 'int b;\n')
        self.write(fs[7], '#include "a.h"\nint c;\n')
        ch, todo, n = trees.sample(self.base, None, 6)
        self.assertEqual((len(ch), len(todo), n), (2, 6, 30))
        self.assertIn(fs[7], todo)                                     # what was edited comes first
        self.assertEqual({f.split('/')[2] for f in todo}, set(folders))
        full = lambda *f: [os.path.join(self.root, x) for x in f]
        self.assertEqual(trees.sample(self.base, full(fs[2]), 6)[1:], ([fs[2]], 30))
        self.assertEqual(trees.sample(self.base, full(h, fs[2]), 6)[1:], ([fs[2]], 30))
        with self.assertRaisesRegex(trees.Fail, 'does not depend'):
            trees.sample(self.base, full(P), 6)

    def test_a_sample_is_never_good(self):
        real, res = (trees.compare, sys.stdout), [{'path': P, 'verdict': 'EQUAL', 'diff': [], 'unsure': [], 'functions': 1}]
        self.write(P, OLD.replace('->a;', '->a + 1;'))
        try:
            for verdict, code in (('EQUAL', 3), ('DIFFERENT', 1), ('UNDECIDED', 1)):
                res[0]['verdict'], sys.stdout = verdict, io.StringIO()
                trees.compare = lambda *a: ([('M', P)], res)
                self.assertEqual(struct_work.main(['check', '--quick', '5', '--base', self.base]), code)
                text = sys.stdout.getvalue()
                self.assertIn('SAMPLE', text.splitlines()[-1])
                self.assertNotIn('GOOD', text.replace('NOT GOOD', ''))
            with self.assertRaises(SystemExit), contextlib.redirect_stderr(io.StringIO()):
                struct_work.main(['register', '--quick', '5'])
        finally:
            trees.compare, sys.stdout = real

    def test_mode(self):
        self.git('update-index', '--chmod=+x', P)
        self.git('commit', '-qm', 'x')
        self.assertIn('file mode', gate.gate(self.base, 'HEAD', {'files': [P]})[1][0][1])


class Lost(unittest.TestCase):
    def types(self, a, b, may=()):
        return lost.types(cxx.Source(a), cxx.Source(b), may)

    def test_members_slots_and_bases(self):
        for a, b, words in (
                ('struct T { int a; bool Check(int x); };', 'struct T { int a; };', ['Check']),
                ('struct T { bool operator==(const T &o) const { return a == o.a; } int a; };', 'struct T { int a; };', ['operator==']),
                ('struct T { virtual int a(); virtual int b(); };', 'struct T { virtual int a(); };', ['b', '1 virtual functions, before 2']),
                ('struct T { virtual int a(); virtual int b(); };', 'struct T { virtual int b(); virtual int a(); };', ['another order']),
                ('#define V virtual int v();\nstruct T { V V int c; };', '#define V virtual int v();\nstruct T { V int c; };', ['before 2']),
                ('struct T_00401000 { int a; bool Check(); };', 'struct T { int a; };', ['Check'])):
            got = self.types(a, b)
            self.assertEqual([x for x, _ in got], [True] * len(words), got)
            for w, (_, g) in zip(words, got):
                self.assertIn(w, g)
        self.assertEqual([x for x, _ in self.types('struct T { int a; int b; };', 'struct T { int a; };', ['T'])], [False])
        self.assertEqual(self.types('struct T : A { int a; };', 'struct T { int a; };'), [(False, 'type T: base none, before A')])

    def test_may_lose_with_and_without_the_address(self):
        a, b = 'struct TTerr_00749540 { int a; int GetX(); };', 'struct TTerr_00749540 { int a; };'
        for may, refused in (((), True), (('TTerr',), False), (('TTerr_00749540',), False), (('TOther_00749540',), True)):
            self.assertEqual([bad for bad, _ in self.types(a, b, may)], [refused], may)

    def test_edits_that_lose_nothing(self):
        for a, b in (('struct T { int f1; char pad_0x04[4]; };', 'struct T { int count; };'), ('struct T { int a, b; };', 'struct T { int b; int a; };'),
                     ('struct T { int arg; int *b; };', 'struct T { int count; int *next; };'), ('struct T { int a; };', 'struct U { int a; };'),
                     ('struct T { virtual int a(); int c; };', 'struct A { virtual int a(); };\nstruct T : A { int c; };')):
            self.assertEqual(self.types(a, b), [], (a, b))

    def test_comments_and_pragmas(self):
        a = ('// two lines about f\n// go on here\n#pragma warning(disable: 4000)\n#pragma code_seg(".text$00401000")\nint f(int a)\n{\n'
             '\treturn a; // the answer\n}\nstruct Gone { int a; }; // seen at 0x00812344\nint x(); // WARNING: Removing unreachable block (ram,0x00812000)\n// same\nint y();\n// same\nint z();\n')
        b = '// two lines about f go on here\n#pragma code_seg(".text$00401000")\nint f(int a)\n{\n\treturn a;\n}\nint x();\n// same\nint z();\n'
        d = lost.scan({P: a.encode()}, {P: b.encode()}, everything=lambda: (set(), {'812000'}, set()))
        self.assertEqual([w for _, w in d['pragmas']], ['#pragma warning(disable: 4000)'])
        self.assertEqual([(r['comment'], r['kind']) for r in d['comments']], [('the answer', 'text'), ('WARNING: Removing unreachable block (ram,0x00812000)', 'tool')])
        self.assertEqual([(r['of'], r['address_gone']) for r in d['project'] if r['kind'] == 'address'], [('type Gone', ['812344'])])
        d = lost.scan({P: a.encode()}, {P: b.encode()}, everything=lambda: ({'the answer', 'seen at 0x00812344'}, {'812344'}, set()))
        self.assertEqual({r['kind'] for r in d['project']} & {'address'}, set())
        self.assertTrue(lost.show(d))

    def test_bases_from_headers(self):
        base = 'class cBase { %s };\n' % ' '.join('virtual void F%d();' % i for i in range(9))
        own = 'class cMine : public cBase { virtual void Go(); };\n'
        new, up = cxx.Source('#include "b.h"\n' + own), {'a.h': cxx.Source(base), 'b.h': cxx.Source('#include "a.h"\n')}
        self.assertEqual(lost.types(cxx.Source(base + own), cxx.Source('#include "b.h"\n' + own.replace('{', '{ int a;')), (), {}, up), [])
        more = cxx.Source('#include "b.h"\n' + own.replace('{', '{ int a;'))                   # (a class with the same text is not looked at)
        self.assertIn('1 virtual functions, before 10', lost.types(cxx.Source(base + own), more)[0][1])
        small = dict(up, **{'a.h': cxx.Source(base.replace('virtual void F8();', ''))})
        self.assertIn('9 virtual functions, before 10', lost.types(new, more, (), up, small)[0][1])
        self.assertEqual(lost.types(new, more, (), up, up), [])
        self.assertEqual(lost.types(new, more, ('cBase',), up, small), [])                       # allowed for the base: not refused again

    def test_equal_messages_are_one_line(self):
        rows = [('f%d.cpp' % i, 'type cGZWin: 1 virtual functions, before 303') for i in range(113)] + [('g.cpp', 'other')]
        self.assertEqual(lost.grouped(rows), ['113 files, f0.cpp ...: type cGZWin: 1 virtual functions, before 303', 'g.cpp: other'])

    def test_type_from_a_header(self):
        a, b = 'struct R { int l; bool Meet(int); };\nR *f();\n', '#include "R.h"\nR *f();\n'
        d = lost.scan({P: a.encode()}, {P: b.encode()}, heads={'R.h': 'struct R { int l; };'})
        self.assertEqual(d['shared'], [{'type': 'R', 'header': 'R.h', 'files': 1, 'lacks': {'Meet': 1}}])


class Report(unittest.TestCase):
    def test_accepted_with_its_reason(self):
        r = {'path': P, 'verdict': 'UNDECIDED', 'diff': [], 'unsure': ['x'], 'functions': 1, 'accepted': 'an unused inline copy'}
        text = '\n'.join(struct_work.show_check([r]))
        self.assertIn('1 ACCEPTED', text)
        self.assertIn('an unused inline copy', text)
        self.assertNotIn('UNDECIDED', text)

    def test_one_name_in_two_sources_counts_once(self):
        r = {'path': P, 'verdict': 'EQUAL', 'diff': [], 'unsure': [], 'functions': 1, 'ren': {'?f@@YAXXZ': ['?g@@YAXXZ']}, 'bind': {'?g@@YAXXZ': 0x401000}}
        text = struct_work.show_check([r, dict(r, path=P.replace('Foo.cpp', 'Bar.cpp'))])
        self.assertIn('linker names changed: 1 (1 new', '\n'.join(text))
        self.assertEqual(sum('?g@@YAXXZ' in x for x in text), 1)

    def test_every_option_is_explained(self):
        args = [sys.executable, os.path.join(os.path.dirname(struct_work.__file__), 'sc4.py'), 'struct', 'verify', '--help']
        r = subprocess.run(args, capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stderr)
        listed = r.stdout[r.stdout.index('options:'):]
        for o in ('--base BASE', '--head HEAD', '--pr ', '--accept ACCEPT', '--jobs JOBS'):
            self.assertRegex(listed, re.escape(o) + r'\s+\S')

    def test_a_source_of_which_nothing_is_placed(self):
        def judge(rows, shard={}, **k):
            r = dict({'path': P, 'verdict': 'UNDECIDED', 'diff': [], 'unsure': ['no function to compare'], 'functions': 0, 'unplaced': True}, **k)
            struct_work.accept([r], shard, rows)
            return r.get('accepted'), ' '.join(r['unsure'])
        self.assertEqual(judge({P: 'read by hand'})[0], 'read by hand')
        for rows, shard in (({}, {}), ({P: ' '}, {}), ({}, {P: 'read by hand'})):     # no reason in --accept: refused, and it says why
            got = judge(rows, shard)
            self.assertIsNone(got[0])
            self.assertIn('nothing of this object is placed', got[1])
        got = judge({P: 'read by hand'}, unplaced=False)                              # something is placed, but was not compared
        self.assertIsNone(got[0])
        self.assertIn('cannot be accepted: no function of it was compared', got[1])
        self.assertEqual(judge({P: 'x'}, unplaced=False, functions=1)[0], 'x')
        self.assertEqual(judge({}, {P: 'y'}, unplaced=False, functions=1)[0], 'y')

    def test_undecided_is_shown(self):
        r = {'path': P, 'verdict': 'UNDECIDED', 'diff': [], 'unsure': ['x'], 'functions': 1}
        self.assertIn('1 UNDECIDED', struct_work.show_check([r])[0])

    def test_statement_before(self):
        old = b'extern int PTR_FUN_00abcb60;\nvoid f(int *a) { a[1] = 0; *a = (int)&PTR_FUN_00abcb60; }'
        self.assertEqual(gate.before('vtable = &PTR_FUN_00abcb60', old), '*a = (int)&PTR_FUN_00abcb60')
        self.assertEqual(gate.before('vtable = &PTR_FUN_00abcb60', b'int a;'), '')

    def test_occurrences_and_issues(self):
        a = b'int f();\nint g();\nint h();\nint x = 0;\n'
        c, n, _ = gate.issue_table({P: a}, {}, set(), {})
        self.assertEqual((c[P]['decl-unused'], n), (3, 1))


class SameWord(unittest.TestCase):
    """a new name for an address whose word is in the file already: harmless only if it cannot have meant this function before"""
    N, F = '?Write@cFoo@@QAE_NPAX@Z', '?Write@@YAXH@Z'

    def test_harmless(self):
        for n, old in ((self.N, 'struct V { virtual void Write(); };\nvoid Run(V *v) { v->Write(); }'), (self.N, 'void Write(int);  // cFoo::Write'),
                       (self.N, 'class cFoo { int a; bool Init(); };\nvoid Write(int);'), (self.N, 'class cFoo;\nstruct cBar { void Write(); };'),
                       (self.F, 'struct V { virtual void Write(); };\nvoid Run(V *v) { v->Write(); v->V::Write(); }'), (self.F, '// Write\nvoid Run();'), (self.N, '#define VC0(o,n) ((V0*)(o))->s##n()\nstruct cBar { void Write(); };')):
            self.assertFalse(trees.meant_before(n, old, ''), old)

    def test_not_proven(self):
        for n, old, heads in ((self.N, 'class cFoo { bool Write(void *); };', ''), (self.N, 'class cFoo { bool Init(); };', 'class cFoo { bool Write(void *); };'),
                              (self.N, 'struct A { void Write(); };\ntypedef A cFoo;', ''), (self.N, 'bool cFoo::Write(void *p) { return true; }', ''),
                              (self.F, 'void Write(int);', ''), (self.F, 'struct V { friend void Write(int); };', ''), (self.F, 'void f() { ::Write(1); }', ''),
                              (self.F, 'int a;', 'void Write(int);'), (self.F, '#define W Write(1)\nint a;', ''), (self.N, '#define D(a) W##a\nclass cFoo;', ''),
                              (self.N, 'class cFoo { struct { int a; } b; bool Write(void *); };', ''), ('?Write@?$X@H@@QAEXXZ', 'int a;', '')):
            self.assertTrue(trees.meant_before(n, old, heads), old)


def obj(path, callee, more=()):
    """an object with one function at 00401000 that calls `callee`; `more`: names it asks for without using them"""
    names = ['?f@@YAXXZ', callee, *more]
    strings, at = b'', []
    for n in names:
        at.append(4 + len(strings))
        strings += n.encode() + b'\0'
    seg, code = b'.text$00401000\0', b'\xe8\0\0\0\0\xc3'
    strings += seg
    raw = 60
    sec = b'/%-7d' % (4 + len(strings) - len(seg)) + struct.pack('<IIIIIIHHI', 0, 0, len(code), raw, raw + len(code), 0, 1, 0, 0x60000020)
    body = code + struct.pack('<IIH', 1, 1, 20)
    syms = b''.join(struct.pack('<IIIhHBB', 0, a, 0, int(i == 0), 0x20, 2, 0) for i, a in enumerate(at))
    with open(path, 'wb') as f:
        f.write(struct.pack('<HHIIIHH', 0x14C, 1, 0, raw + len(body), len(names), 0, 0) + sec + body + syms + struct.pack('<I', 4 + len(strings)) + strings)


def coff_object(path, sections, symbols):
    """sections: (name, characteristics, data or size, [(offset, symbol index, type)], COMDAT selection); symbols: (name, value, section, type, class).
    The section symbols come after the given ones"""
    strings, heads, body, at = b'', b'', b'', 20 + 40 * len(sections)

    def text(s):
        nonlocal strings
        strings += s.encode() + b'\0'
        return 4 + len(strings) - len(s) - 1
    syms = b''.join(struct.pack('<IIIhHBB', 0, text(n), v, s, t, c, 0) for n, v, s, t, c in symbols)
    for i, (name, chars, data, relocs, sel) in enumerate(sections):
        size, data = (data, b'') if isinstance(data, int) else (len(data), data)
        raw = at + len(body)
        body += data + b''.join(struct.pack('<IIH', *r) for r in relocs)
        n = text(name)
        heads += b'/%-7d' % n + struct.pack('<IIIIIIHHI', 0, 0, size, raw if data else 0, raw + len(data), 0, len(relocs), 0, chars)
        syms += struct.pack('<IIIhHBB', 0, n, 0, i + 1, 0, 3, 1) + struct.pack('<IHHIHB3x', size, len(relocs), 0, 0, 0, sel)
    with open(path, 'wb') as f:
        f.write(struct.pack('<HHIIIHH', 0x14C, len(sections), 0, at + len(body), len(syms) // 18, 0, 0) + heads + body + syms + struct.pack('<I', 4 + len(strings)) + strings)


class Static(unittest.TestCase):
    """what carries the name of a function: its static variables, their guard and its exception handler"""
    OLD, NEW = '?Slot097@cGZWin@@UAEXXZ', '?SetAreaToDrawTo@cGZWin@@UAEXXZ'

    def compile(self, d, name):
        path = os.path.join(d, 'x.obj')
        coff_object(path, [('.text$00401000', 0x60000020, b'\xa1\0\0\0\0\xa1\0\0\0\0\xc3', [(1, 1, 6), (6, 2, 6)], 0), ('.bss', 0xC0000080, 1, [], 0), ('.bss', 0xC0000080, 4, [], 0),
                           ('.text$x', 0x60001020, b'\xc3', [], 2)],
                    [(name, 0, 1, 0x20, 2), ('?has@?P@?%s@4_NA' % name, 0, 2, 0, 3), ('?$S1@?P@?%s@4IA' % name, 0, 3, 0, 3), ('__ehhandler$' + name, 0, 4, 0, 3)])
        return path

    def test_renamed_with_the_function(self):
        with tempfile.TemporaryDirectory() as d:
            row = '%s bss  # %s  src/game/cFoo/Foo.cpp\n'
            texts = {'decompiled.txt': '00401000 B text  # %s  src/game/cFoo/Foo.cpp\n' % self.OLD + row % ('00BAC05C 1', '?has@?P@?%s@4_NA' % self.OLD) + row % ('00BAC060 4', '?$S1@?P@?%s@4IA' % self.OLD),
                     'symbols_src.txt': '', 'symbols.txt': '', 'symbols_placeholder.txt': '',
                     'place/src/Foo.map': 'S ?has@?P@?%s@4_NA .bss$00BAC05C\nL ?has@?P@?%s@4_NA\nS ?$S1@?P@?%s@4IA .bss$00BAC060\n' % ((self.OLD,) * 3)}
            for p, t in texts.items():
                os.makedirs(os.path.dirname(os.path.join(d, p)), exist_ok=True)
                with open(os.path.join(d, p), 'w', newline='') as f:
                    f.write(t)
            os.mkdir(os.path.join(d, 'new'))
            c = objeq.Compare(self.compile(d, self.OLD), self.compile(os.path.join(d, 'new'), self.NEW), objeq.Names(d), 'Foo', True)
            self.assertEqual(c.verdict, 'EQUAL')
            r = dict(path=P, verdict='EQUAL', ren={k: sorted(v) for k, v in c.ren.items()}, bind=c.bind, kind=c.kind, undefined=c.undefined, was_defined=c.was_defined, defined=c.defined, weak=c.weak, static=c.static)
            real, register.EP = register.EP, d
            names, objeq.Names = objeq.Names, lambda real=objeq.Names: real(d)
            try:
                new, bad, _ = register.plan([r], 1)
            finally:
                register.EP, objeq.Names = real, names
            self.assertEqual(bad, [])
            for p in ('decompiled.txt', 'place/src/Foo.map'):
                self.assertEqual(new[p], texts[p].replace(self.OLD, self.NEW))


class DroppedByName(unittest.TestCase):
    """a placed function calls an inline copy that drops.txt drops for the original's; the copy gets another name and other code at once"""
    OLD, NEW, AT = '??0?$Ref@UcFoo_00401000@@@@QAE@XZ', '??0?$Ref@UcFoo@@@@QAE@XZ', 0x402000

    def plan(self, edit=lambda r: None):
        with tempfile.TemporaryDirectory() as d:
            texts = {'decompiled.txt': '00401000 6 text  # ?f@@YAXXZ  src/game/cFoo/Foo.cpp\n', 'symbols_src.txt': '', 'symbols_placeholder.txt': '',
                     'symbols.txt': '00402000 F %s\n' % self.OLD, 'place/drops.txt': self.OLD + '\n'}
            for p, t in texts.items():
                os.makedirs(os.path.dirname(os.path.join(d, p)), exist_ok=True)
                with open(os.path.join(d, p), 'w', newline='') as f:
                    f.write(t)
            for n, name, code in (('a', self.OLD, b'\x90\xc3'), ('b', self.NEW, b'\x40\x40\xc3')):
                coff_object(os.path.join(d, n), [('.text$00401000', 0x60000020, b'\xe8\0\0\0\0\xc3', [(1, 1, 20)], 0), ('.text', 0x60001020, code, [], 2)],
                            [('?f@@YAXXZ', 0, 1, 0x20, 2), (name, 0, 2, 0x20, 2)])
            c = objeq.Compare(os.path.join(d, 'a'), os.path.join(d, 'b'), objeq.Names(d), 'Foo', True)
            r = dict(path=P, verdict=c.verdict, accepted='tried', ren={k: sorted(v) for k, v in c.ren.items()}, bind=c.bind, kind=c.kind, asks=c.asks,
                     undefined=c.undefined, was_defined=c.was_defined, defined=c.defined, weak=c.weak, static=c.static)
            edit(r)
            real, register.EP = register.EP, d
            names, objeq.Names = objeq.Names, lambda real=objeq.Names: real(d)
            try:
                new, bad, _ = register.plan([r], 1)
            finally:
                register.EP, objeq.Names = real, names
            return c.asks, new.get('symbols.txt'), bad

    def test_new_name_gets_the_address(self):
        self.assertEqual(self.plan(), ([self.NEW], '00402000 F %s\n' % self.NEW, []))

    def test_refused_without_an_address(self):
        _, _, bad = self.plan(lambda r: r.update(bind={}, ren={}))
        self.assertEqual(len(bad), 1)
        self.assertIn('its inline copy would be linked', bad[0])
        _, _, bad = self.plan(lambda r: r.update(asks=['?gone@@YAXXZ']))
        self.assertIn('?gone@@YAXXZ has no address: unresolved', bad[0])


class UnusedCopy(unittest.TestCase):
    """an inline copy that the build does not use, and the name of a function it calls"""
    def verdict(self, new, linked=True):
        with tempfile.TemporaryDirectory() as d:
            with open(os.path.join(d, 'symbols.txt'), 'w') as f:
                f.write('0048ED90 F ?Intersect@@YAXPAH@Z\n0048ED90 F ?Intersect2@@YAXPAH@Z\n00401100 F ?Other@@YAXXZ\n')
            for n, callee in (('a', '?Intersect@@YAXPAH@Z'), ('b', new)):
                coff_object(os.path.join(d, n), [('.text$00401000', 0x60000020, b'\xe8\0\0\0\0\xc3', [(1, 2 if linked else 3, 20)], 0), ('.text', 0x60001020, b'\xe8\0\0\0\0\x90\xc3', [(1, 2, 20)], 2)],
                            [('?f@@YAXXZ', 0, 1, 0x20, 2), ('?Draw@@YAXXZ', 0, 2, 0x20, 2), (callee, 0, 0, 0x20, 2), ('?Other@@YAXXZ', 0, 0, 0x20, 2)])
            c = objeq.Compare(os.path.join(d, 'a'), os.path.join(d, 'b'), objeq.Names(d), 'Foo', True)
            return c.verdict

    def test_same_address(self):
        self.assertEqual(self.verdict('?Intersect@@YAXAAH@Z'), 'EQUAL')               # the linked code proves the new name
        self.assertEqual(self.verdict('?Intersect2@@YAXPAH@Z', False), 'EQUAL')       # the name files do
        self.assertEqual(self.verdict('?Intersect@@YAXAAH@Z', False), 'UNDECIDED')    # nobody does
        self.assertEqual(self.verdict('?Other@@YAXXZ', False), 'UNDECIDED')           # another function


class Rows(unittest.TestCase):
    """rows of the name files about what no object has any more"""
    def test_map(self):
        r = {'static': ['__ehhandler$?Kept@@YAXXZ'], 'defined': ['?Kept@@YAXXZ'], 'undefined': ['?Asked@@YAXXZ'], 'weak': ['??_EcFoo@@UAEPAXI@Z']}
        rows = ['# made by a tool', 'S ?Placed@@YAXXZ .text$00401000', 'R ?Kept@@YAXXZ', 'R ?Old@@YAXXZ', 'R ?Asked@@YAXXZ', 'R __ehhandler$?Kept@@YAXXZ', 'R .xdata$x~1',
                'N __ehhandler$?Kept@@YAXXZ ?Asked@@YAXXZ$D', 'N ??_EcFoo@@UAEPAXI@Z x', 'N ?Nobody@@YAXXZ y']
        text, n = register.without_void('\r\n'.join(rows) + '\r\n', r)
        self.assertEqual((n, text), (3, '\r\n'.join(rows[:3] + rows[5:9]) + '\r\n'))
        r['defined'].append('?Placed@@YAXXZ')                 # its old name stood for a copy that is gone, the new one for a placed function
        self.assertEqual(register.without_void(rows[1] + '\nR ?Placed@@YAXXZ\n', r), (rows[1] + '\n', 1))

    def test_name_that_is_defined_now(self):
        r = {'static': [], 'defined': ['??0cFoo@@QAE@XZ'], 'undefined': [], 'weak': []}
        row = 'N ??0cFoo@@QAE@XZ ??0cFoo@@QAE@XZ$D\n'          # objplace: no undefined symbol, unless the inline copy goes first
        self.assertEqual(register.without_void(row, r), ('R ??0cFoo@@QAE@XZ\n' + row, 0))
        self.assertEqual(register.without_void('R ??0cFoo@@QAE@XZ\n' + row, r), ('R ??0cFoo@@QAE@XZ\n' + row, 0))

    def test_sections_by_place(self):
        """a header that brings a vtable puts a section before the constant that the map calls the second .rdata"""
        code, data = 0x60000020, 0x40001040

        def compile(d, more, value=b'2222'):
            os.mkdir(d)
            const = [b'1111'] + more + [value, b'3333']
            n = len(const)
            coff_object(os.path.join(d, 'x.obj'), [('.text$00401000', code, b'\xa1\0\0\0\0\xa1\0\0\0\0\xc3', [(1, 1, 6), (6, n - 1, 6)], 0)] + [('.rdata', data, c, [], 2) for c in const],
                        [('?f@@YAXXZ', 0, 1, 0x20, 2)] + [('$T%d' % i, 0, i + 2, 0, 3) for i in range(n)])
            return os.path.join(d, 'x.obj')
        with tempfile.TemporaryDirectory() as d:
            os.makedirs(os.path.join(d, 'place', 'src'))
            text = '# made by a tool\nS .rdata~1 .rdata$00A80000\nS .rdata~1 .rdata$00A80010\n'      # (the first has its new name by then)
            with open(os.path.join(d, 'place', 'src', 'Foo.map'), 'w') as f:
                f.write(text)
            old, names = compile(os.path.join(d, 'a'), []), objeq.Names(d)
            same = objeq.Compare(old, compile(os.path.join(d, 'b'), []), names, 'Foo', True)
            self.assertEqual((same.rows, same.unsure), ({}, []))
            more = objeq.Compare(old, compile(os.path.join(d, 'c'), [b'vtab']), names, 'Foo', True)
            self.assertEqual((more.diff, more.rows), ([], {2: ('.rdata~1', '.rdata~2')}))
            self.assertEqual(register.renumbered(text, more.rows), (text[:-len('1 .rdata$00A80010\n')] + '2 .rdata$00A80010\n', []))
            self.assertEqual(len(register.renumbered('S .data x\n', more.rows)[1]), 1)
        with tempfile.TemporaryDirectory() as d:             # nothing leads to it, and nothing is like it
            a, b = [coff.Obj(compile(os.path.join(d, n), [], v)) for n, v in (('a', b'2222'), ('b', b'4444'))]
            self.assertEqual(objeq.positions([['S', '.rdata~2', 'x']], a, b, {}), ({}, [(0, '.rdata~2')]))

    def test_placeholders(self):
        r = {'defined': ['a'], 'undefined': ['b'], 'weak': ['c']}
        self.assertEqual(register.orphans({'a', 'b', 'c', 'd', 'e'}, [r], {'d': {'x.obj'}}), {'e'})

    def test_last_build_of_other_sources(self):
        import hashlib
        with tempfile.TemporaryDirectory() as d:
            os.makedirs(os.path.join(d, 'src'))
            for n in 'ab':
                with open(os.path.join(d, 'src', n + '.cpp'), 'wb') as f:
                    f.write(n.encode())
            built = {'src/a.cpp': hashlib.sha1(b'a').hexdigest(), 'src/b.cpp': 'other', 'src/gone.cpp': 'x', 'place/src/a.map': 'x'}
            self.assertEqual(register.outdated(built, {}, set(), d), ['src/b.cpp', 'src/gone.cpp'])
            self.assertEqual(register.outdated(built, {}, {'src/b.cpp', 'src/gone.cpp'}, d), [])

    def test_message_names_the_error(self):
        argv, sys.argv = sys.argv, ['x']
        try:
            import intq2
        finally:
            sys.argv = argv
        out = 'placing\nobjplace: srcraw\\F152_wb.obj: no section defines ?Slot008@cWinB152@@WNI@AEXXZ\nx.obj : error LNK2001: unresolved external symbol y\nBUILD FAILED\n'
        got = intq2.build_errors(out)
        self.assertIn('no section defines ?Slot008@cWinB152@@WNI@AEXXZ', got[0])
        self.assertEqual(len(got), 3)
        self.assertEqual(intq2.build_errors('DIFFERENT: 3 bytes\n'), [])


class Reports(unittest.TestCase):
    def test_other_slots_are_named(self):
        with tempfile.TemporaryDirectory() as d:
            for n, order in (('a', (1, 2)), ('b', (2, 1))):
                coff_object(os.path.join(d, n), [('.text$00401000', 0x60000020, b'\xc3', [], 0), ('.rdata', 0x40001040, bytes(8), [(0, order[0], 6), (4, order[1], 6)], 2)],
                            [('?f@@YAXXZ', 0, 1, 0x20, 2), ('?A@@YAXXZ', 0, 0, 0x20, 2), ('?B@@YAXXZ', 0, 0, 0x20, 2), ('??_7cFoo@@6B@', 0, 2, 0, 2)])
            c = objeq.Compare(os.path.join(d, 'a'), os.path.join(d, 'b'), objeq.Names(d), 'Foo', True)
        self.assertEqual(c.verdict, 'UNDECIDED')
        self.assertTrue(c.unsure[0].endswith('slot 0 ?B@@YAXXZ, before ?A@@YAXXZ; slot 1 ?A@@YAXXZ, before ?B@@YAXXZ'), c.unsure)

    def test_long_lists_stay_short(self):
        used = {'name%d' % i: ['file%d.obj' % j for j in range(i)] for i in range(1, 99)}
        d = register.short(used)
        self.assertEqual((d['names'], len(d['files'])), (98, 20))
        self.assertEqual(d['files']['name98'], {'count': 98, 'first': ['file0.obj', 'file1.obj', 'file10.obj']})

    def test_a_file_of_templates_counts_its_functions(self):
        with tempfile.TemporaryDirectory() as d:
            os.makedirs(os.path.join(d, 'place', 'src'))
            with open(os.path.join(d, 'place', 'src', 'Foo.map'), 'w') as f:
                f.write('S ??$f@H@@YAXH@Z .text$00401000\n')
            coff_object(os.path.join(d, 'a'), [('.text', 0x60001020, b'\xc3', [], 2)], [('??$f@H@@YAXH@Z', 0, 1, 0x20, 2)])
            c = objeq.Compare(os.path.join(d, 'a'), os.path.join(d, 'a'), objeq.Names(d), 'Foo', True)
        self.assertEqual((c.verdict, c.functions), ('EQUAL', 1))


class Exchanged(unittest.TestCase):
    """two functions whose names change places, in a commit that has the exchange in its tables"""
    A, B, OWN = '?Start@T@@QAEXXZ', '?Restart@T@@QAEXXZ', '.text$00401000'

    def compare(self, old, new, exchanged=True):
        """old, new: (the function at 00401000, the function it calls)"""
        table = '00401000 F %s\n00402000 F %s\n'
        with tempfile.TemporaryDirectory() as d:
            for n, (own, called) in (('a', old), ('b', new)):
                coff_object(os.path.join(d, n), [(self.OWN, 0x60000020, b'\xe8\0\0\0\0\xc3', [(1, 1, 20)], 0)], [(own, 0, 1, 0x20, 2), (called, 0, 0, 0x20, 2)])
            with open(os.path.join(d, 'symbols.txt'), 'w') as f:
                f.write(table % ((self.B, self.A) if exchanged else (self.A, self.B)))
            names = objeq.Names(d)
            before = objeq.OldNames({'symbols.txt': table % (self.A, self.B)}) if exchanged else None
            c = objeq.Compare(os.path.join(d, 'a'), os.path.join(d, 'b'), names, 'Foo', True, before)
            return c.verdict, dict(c.ren), c.had

    def test_is_not_registered_again(self):
        self.assertEqual(self.compare((self.A, self.B), (self.B, self.A)), ('EQUAL', {}, []))
        self.assertEqual(self.compare(('?f@@YAXXZ', self.B), ('?f@@YAXXZ', self.A)), ('EQUAL', {}, []))

    def test_a_source_that_kept_the_old_name_is_seen(self):
        self.assertEqual(self.compare(('?f@@YAXXZ', self.B), ('?f@@YAXXZ', self.B))[0], 'DIFFERENT')

    def test_after_the_commit(self):
        self.assertEqual(self.compare(('?f@@YAXXZ', self.B), ('?f@@YAXXZ', self.B), False), ('EQUAL', {}, []))
        self.assertEqual(self.compare(('?f@@YAXXZ', self.B), ('?f@@YAXXZ', self.A), False)[0], 'DIFFERENT')


class DroppedCopy(unittest.TestCase):
    """an inline copy the build drops for the original's: another type in its name and other code at once"""
    def compare(self, old, new, drops=True):
        """old, new: (name, code) of the copy the linked function calls"""
        with tempfile.TemporaryDirectory() as d:
            for n, (name, code) in (('a', old), ('b', new)):
                coff_object(os.path.join(d, n), [('.text$00401000', 0x60000020, b'\xe8\0\0\0\0\xc3', [(1, 1, 20)], 0), ('.text', 0x60001020, code, [], 2)],
                            [('?f@@YAXXZ', 0, 1, 0x20, 2), (name, 0, 2, 0x20, 2)])
            os.makedirs(os.path.join(d, 'place'))
            for f, t in (('symbols.txt', '00402000 F %s\n' % old[0]), ('place/drops.txt', old[0] * drops + '\n')):
                with open(os.path.join(d, *f.split('/')), 'w') as h:
                    h.write(t)
            c = objeq.Compare(os.path.join(d, 'a'), os.path.join(d, 'b'), objeq.Names(d), 'Foo', True)
            return c.verdict, dict(c.ren), c.bind

    def test_is_undecided_and_registered(self):
        old, new = ('??$g@UcLot_00401000@@@@YAXXZ', b'\x90\xc3'), ('??$g@VcLot@@@@YAXXZ', b'\x40\x40\xc3')
        self.assertEqual(self.compare(old, new), ('UNDECIDED', {old[0]: {new[0]}}, {new[0]: 0x402000}))
        self.assertEqual(self.compare(old, new, False)[0], 'DIFFERENT')
        self.assertEqual(self.compare(old, ('??$h@VcLot@@@@YAXXZ', new[1]))[0], 'DIFFERENT')
        self.assertEqual(self.compare(old, (new[0], old[1]))[0], 'EQUAL')


class Unplaced(unittest.TestCase):
    def unplaced(self, files, sections):
        with tempfile.TemporaryDirectory() as d:
            os.makedirs(os.path.join(d, 'place', 'src'))
            for n, t in files.items():
                with open(os.path.join(d, *n.split('/')), 'w') as f:
                    f.write(t)
            for n, code in (('a', b'\x90\xc3'), ('b', b'\x40\xc3')):
                coff_object(os.path.join(d, n), [('.text', 0x60001020, code, [], 2)] + sections, [('?g@@YAXXZ', 0, 1, 0x20, 2)])
            c = objeq.Compare(os.path.join(d, 'a'), os.path.join(d, 'b'), objeq.Names(d), 'Foo', True)
            return c.verdict, c.unplaced

    def test_nothing_or_something_is_placed(self):
        self.assertEqual(self.unplaced({'place/src/Foo.map': 'R ?g@@YAXXZ\n'}, []), ('UNDECIDED', True))
        for files, sections in (({'decompiled.txt': '00401000 2 text # ?h@@YAXXZ src/game/Foo.cpp\n'}, []),
                                ({'place/src/Foo.map': 'S ?h@@YAXXZ .text$00401000\n'}, []), ({}, [('.data', 0xC0000040, b'\1\0\0\0', [], 0)])):
            self.assertFalse(self.unplaced(files, sections)[1], (files, sections))


class Copies(unittest.TestCase):
    def compare(self, old, new):
        """old, new: ([(name, code)] of inline copies, a function of the file is linked?)"""
        with tempfile.TemporaryDirectory() as d:
            for n, (copies, linked) in (('a', old), ('b', new)):
                coff_object(os.path.join(d, n), [('.text$00401000', 0x60000020, b'\xc3', [], 0)] * linked + [('.text', 0x60001020, c, [], 2) for _, c in copies],
                            [('?f@@YAXXZ', 0, 1, 0x20, 2)] * linked + [(s, 0, i + 1 + linked, 0x20, 2) for i, (s, _) in enumerate(copies)])
            c = objeq.Compare(os.path.join(d, 'a'), os.path.join(d, 'b'), objeq.Names(d), 'Foo', True)
            return c.verdict, len(c.extra)

    def test_instances_of_one_template(self):
        x, y = ('??$g@URec_00401000@@@@YAXXZ', b'\x90\xc3'), ('??$g@URec_00402000@@@@YAXXZ', b'\x40\xc3')
        self.assertEqual(self.compare(([x, y], 1), ([y, x], 1)), ('EQUAL', 0))
        self.assertEqual(self.compare(([x, y], 1), ([(x[0], y[1]), (y[0], x[1])], 1))[0], 'UNDECIDED')
        z = ('??$g@URec@@@@YAXXZ', y[1])                                      # one of them lost its address
        self.assertEqual(self.compare(([x, y], 1), ([x, z], 1)), ('EQUAL', 0))
        self.assertEqual(self.compare(([x, y], 1), ([z, x], 1)), ('EQUAL', 0))

    def test_no_linked_function(self):
        x, y = ('?g@@YAXXZ', b'\x90\xc3'), ('?h@@YAXXZ', b'\x40\xc3')
        self.assertEqual(self.compare(([x, y], 0), ([y, x], 0)), ('EQUAL', 0))
        self.assertEqual(self.compare(([x, y], 0), ([x, (y[0], x[1])], 0))[0], 'UNDECIDED')
        self.assertEqual(self.compare(([x, y], 0), ([x], 0))[0], 'UNDECIDED')


class Directives(unittest.TestCase):
    def verdict(self, old, new):
        with tempfile.TemporaryDirectory() as d:
            for n, s in (('a', old), ('b', new)):
                coff_object(os.path.join(d, n), [('.text$00401000', 0x60000020, b'\xc3', [], 0), ('.drectve', 0x100A00, s, [], 0)], [('?f@@YAXXZ', 0, 1, 0x20, 2)])
            c = objeq.Compare(os.path.join(d, 'a'), os.path.join(d, 'b'), objeq.Names(d), 'Foo', True)
            return c.verdict, len(c.note)

    def test_default_libraries_are_a_note(self):
        lib = b'-defaultlib:LIBC /DEFAULTLIB:"libcpmt" '
        self.assertEqual(self.verdict(lib, lib), ('EQUAL', 0))
        self.assertEqual(self.verdict(b'-defaultlib:LIBC ', lib), ('EQUAL', 1))
        for w in (b'/EXPORT:_f ', b'/INCLUDE:_f ', b'/MERGE:.a=.b ', b'/NODEFAULTLIB:libc ', b'/ALTERNATENAME:_a=_b '):
            self.assertEqual(self.verdict(lib, lib + w)[0], 'DIFFERENT', w)
            self.assertEqual(self.verdict(lib + w, b'')[0], 'DIFFERENT', w)

    def test_the_build_links_without_default_libraries(self):
        with open(os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'reconstruction', 'build.bat')) as f:
            links = [x for x in f if re.match(r'\s*link\s', x, re.I)]
        self.assertTrue(links and all('/NODEFAULTLIB ' in x for x in links), links)


HEAD = '''struct cBig { int a, b, c; };
struct cPoint { cPoint() {} int x, y; };
struct cUnknown { virtual int QueryInterface(int, void **) = 0; virtual int AddRef() = 0; virtual int Release() = 0; };
'''
FACE = '''class cThing : public cUnknown   // vtable 0x00A90000
{
public:
	virtual void Start(int a) = 0;   // slot 3, 0x00401030
	virtual void Stop(int a) = 0;   // +0x10
	virtual cPoint Where() const = 0;
	virtual void Fill(int color, const cBig *area) = 0;   // slot 7
	virtual void Fill(int color) = 0;   // slot 6
	virtual void Take(cBig big, bool all) = 0;   // slot 8; calls slot 9
};
'''


class Slots(unittest.TestCase):
    """declarations of virtual functions against the class tables and the bytes that the functions pop"""
    H = 'reconstruction/include/cThing.h'

    def scan(self, new, old=FACE):
        pops, names = [8, 0, 0, 4, 4, 4, 4, 8, 16], 'QueryInterface AddRef Release Start Stop Where Fill Fill Take'.split()
        prog = vslots.Program('no such folder')
        prog.md, prog.tables = True, {0xA90000: (9, 'cThing', 0)}
        prog.entry = {(0xA90000, i): 0x401000 + 16 * i for i in range(9)}
        prog.names[0xA90000] = {i: (n, None) for i, n in enumerate(names)}
        prog.pops = lambda va: pops[(va - 0x401000) // 16] if va else None
        read = lambda t: lambda p: {self.H: HEAD + t}.get(p)
        d = vslots.scan({self.H: (HEAD + old).encode()}, {self.H: (HEAD + new).encode()}, read(old), read(new), prog)
        return [(k, w.split('(')[0].split()[-1]) for _, _, k, w in d['found']], d

    def test_right(self):
        found, d = self.scan(FACE, '')
        self.assertEqual((found, d['slots'], d['compared']), ([], 6, 6))

    def test_nested_enum_is_no_structure(self):
        prog = vslots.Program('no such folder')
        nested = 'struct tagKind { enum Type { A = 0, B = 1 }; };\nclass cThing : public cUnknown   // vtable 0x00A90000\n{\npublic:\n\tvirtual tagKind::Type Get() const = 0;   // slot 3\n\tvirtual void Set(tagKind::Type kind) = 0;   // slot 4\n};\n'
        self.assertEqual([vslots.kind(x) for x in ('tagKind::Type', 'tagKind::Type kind', 'const tagKind::Type &kind')], ['Type', 'Type', 'Type &'])
        prog.md, prog.tables, prog.entry = True, {0xA90000: (5, 'cThing', 0)}, {(0xA90000, i): 0x401000 + i for i in range(5)}
        prog.names[0xA90000] = {i: (n, None) for i, n in enumerate('QueryInterface AddRef Release Get Set'.split())}
        prog.pops = lambda va: [8, 0, 0, 0, 4][va - 0x401000] if va else None
        read = lambda p: {self.H: HEAD + nested}.get(p)
        d = vslots.scan({self.H: HEAD.encode()}, {self.H: (HEAD + nested).encode()}, {self.H: HEAD}.get, read, prog)
        self.assertEqual((d['found'], d['compared']), ([], 2))

    def test_wrong(self):
        lines = FACE.split('\n')
        swap = lambda i, j: '\n'.join(lines[:i] + [lines[j], lines[i]] + lines[j + 1:])
        self.assertIn(('slot', 'Start'), self.scan(swap(3, 4))[0])
        self.assertIn(('address', 'Start'), self.scan(swap(3, 4))[0])
        bare = lambda t: re.sub(r' *//(?! vtable).*', '', t)
        self.assertEqual(self.scan(bare(swap(3, 4)))[0], [('name', 'Stop'), ('name', 'Start')])
        self.assertEqual(self.scan(bare(swap(6, 7)))[0], [('ret', 'Fill')] * 2)
        self.assertEqual(self.scan(FACE.replace('cBig big, bool all', 'cBig big'))[0], [('ret', 'Take')])
        self.assertEqual(self.scan(FACE.replace('cPoint Where', 'const cPoint *Where'))[0], [('ret', '*Where')])

    def test_a_guessed_vtable(self):
        """no vtable carries the name of the interface: one of an unrelated class that is as long as an incomplete declaration must not contradict it"""
        args = ['int a', '', 'int a, int b', 'int a', '', 'int a', 'int a', 'int a, int b, int c', '']
        full = ['virtual void Do%s(%s) = 0;' % ('ABCDEFGHI'[i], a) for i, a in enumerate(args)]
        pops = [8, 0, 0] + [4 * len(vslots.split_args(a)) for a in args]
        prog = vslots.Program('no such folder')
        prog.exe, prog.md = True, True
        prog.faces['cLone'] = {i: ('Do' + 'ABCDEFGHI'[i - 3], tuple(map(vslots.kind, vslots.split_args(a)))) for i, a in enumerate(args, 3)}
        wrong = pops[:8] + [0] + pops[9:]
        prog.at, prog.pops = lambda t, i: (t, i), lambda f: (pops if f[0] == 0xA90000 else wrong)[f[1]]

        def found(n, tables):
            prog.tables = tables
            t = HEAD + 'class cLone : public cUnknown\n{\npublic:\n\t%s\n};\n' % '\n\t'.join(full[:n - 3])
            d = vslots.scan({self.H: HEAD.encode()}, {self.H: t.encode()}, {self.H: HEAD}.get, {self.H: t}.get, prog)
            return d['found'], d['compared']
        self.assertEqual(found(10, {0xA80000: (10, 'cOther', 0), 0xA90000: (12, 'Class_00A90000', 0)}), ([], 7))
        self.assertEqual(found(12, {0xA80000: (12, 'cOther', 0)}), ([], 8))      # nothing better: the slot counts as not compared

    def test_what_was_there_before_is_counted_only(self):
        wrong = FACE.replace('cBig big, bool all', 'cBig big')
        found, d = self.scan(wrong.replace('int a) = 0;   // +0x10', 'int now) = 0;   // +0x10'), wrong)
        self.assertEqual((found, d['before']), ([], 1))

    def layout(self, old, new):
        d = self.scan(new, old)[1]
        return [w for _, _, w in d['layout']], d['blind']

    def test_before_and_after_without_a_table(self):
        a = 'class cOwn : public cUnknown {\n\tvirtual void SetNative(unsigned c) = 0;\n\tvirtual void SetRGB(char r, char g, char b) = 0;\n\tvirtual void Go() = 0;\n};\n'
        same = a.replace('SetNative(unsigned c)', 'Set(char r, char g, char b)').replace('SetRGB(char r, char g, char b)', 'Set(unsigned c)')
        self.assertEqual(self.layout(a, a.replace('SetNative', 'SetFill')), ([], []))
        self.assertEqual(self.layout(a, same), ([], []))                                      # declared in reverse: every function keeps its slot
        turned = a.replace('SetNative', 'Set').replace('SetRGB', 'Set')
        self.assertEqual(self.layout(a, turned), (['cOwn: Set(unsigned) in slot 4, before 3 as SetNative; Set(char, char, char) in slot 3, before 4 as SetRGB'], []))
        mine = 'class cBase : public cUnknown { virtual void One() = 0;%s };\nclass cMine : public cBase { virtual void Own(); };\n'
        self.assertEqual(self.layout(mine % '', mine % ' virtual void Two() = 0;')[0], ['cMine: Own() in slot 5, before 4'])      # the class text is the same
        self.assertEqual(self.layout(mine % ' virtual void Two() = 0;', mine % '')[0], ['cBase: 4 slots, before 5', 'cMine: Own() in slot 4, before 5', 'cMine: 5 slots, before 6'])
        two = 'class cSide { virtual void Slot8(); };\nclass cTwo : public cUnknown, public cSide { virtual void Slot8(); };\n'
        self.assertEqual(self.layout(two, two.replace('class cSide { virtual void Slot8()', 'class cSide { virtual void Other()'))[0], ['cTwo: Slot8() in slot 3, before 0 of vtable 2'])
        self.assertEqual(self.layout('class cX : public cNobody { virtual void Go(); };', 'class cX : public cNobody { virtual void Go(int); };')[1], [(self.H, 'cX')])

    def test_not_an_override(self):
        found, d = self.scan(FACE + 'class cMine : public cThing { virtual void Start(); };\nclass cOther : public cNobody { virtual void Go(); };\n')
        self.assertEqual(found, [('base', 'Start')])
        self.assertIn('cOther: a base is not known', d['open'])


class Undefined(unittest.TestCase):
    """a name the linker has to find: same bytes, but the program links only if a name file knows it"""
    def compare(self, new, more=()):
        with tempfile.TemporaryDirectory() as d:
            with open(os.path.join(d, 'symbols.txt'), 'w') as f:
                f.write('00524970 F ?g@@YAXH@Z\n00524970 F ?g2@@YAXH@Z\n00524980 F ?other@@YAXXZ\n00B18B80 D __fltused\n')
            with open(os.path.join(d, 'decompiled.txt'), 'w') as f:
                f.write('00401000 6 text  # ?f@@YAXXZ  src/game/cFoo/Foo.cpp\n')
            a, b = os.path.join(d, 'a.obj'), os.path.join(d, 'b.obj')
            obj(a, '?g@@YAXH@Z')
            obj(b, new, more)
            c = objeq.Compare(a, b, objeq.Names(d), 'Foo', True)
            return c.verdict, c.unbound

    def test_names(self):
        self.assertEqual(self.compare('?g@@YAXH@Z'), ('EQUAL', {}))
        self.assertEqual(self.compare('?g2@@YAXH@Z', ['__fltused']), ('EQUAL', {}))
        self.assertEqual(self.compare('?other@@YAXXZ')[0], 'DIFFERENT')
        self.assertEqual(self.compare('?g@@YAXPAM@Z'), ('EQUAL', {'?g@@YAXPAM@Z': 0x524970}))
        self.assertEqual(self.compare('?g@@YAXH@Z', ['?nobody@@YAXXZ']), ('UNDECIDED', {}))
        r = {'path': P, 'verdict': 'EQUAL', 'diff': [], 'unsure': [], 'unbound': {'?g@@YAXPAM@Z': 0x524970}}
        self.assertIn('00524970 ?g@@YAXPAM@Z', '\n'.join(struct_work.show_check([r])))


class Names(unittest.TestCase):
    def changes(self, a, b):
        f = '#pragma code_seg(".text$0068D1E0")\nint cSC4AuraSimulator::%s() { return 1; }\n#pragma code_seg(".text$0068D200")\nint cSC4AuraSimulator::%s() { return 2; }\n'
        return original.compare(original.rows({P: (f % a).encode()}, {P: (f % b).encode()}))

    def test_swapped_names(self):
        good, bad = ('GetMaxMayorRating', 'GetMinMayorRating'), ('GetMinMayorRating', 'GetMaxMayorRating')
        self.assertEqual([va for _, va, _ in self.changes(good, bad)], ['0068D1E0', '0068D200'])
        self.assertEqual([va for _, va, _ in self.changes(('FUN_0068d1e0', 'FUN_0068d200'), bad)], ['0068D1E0', '0068D200'])
        self.assertEqual(self.changes(bad, good), [])
        self.assertEqual(self.changes(('FUN_0068d1e0', 'FUN_0068d200'), good), [])
        self.assertEqual(self.changes(bad, tuple(x + '_0068D1E0' for x in bad)), [])         # was so before

    def test_declared_with_its_address(self):
        b = b'struct cSC4AuraSimulator { int GetMinMayorRating(); // 0x0068D1E0\n};'
        self.assertEqual([va for _, va, _ in original.compare(original.rows({P: None}, {P: b}))], ['0068D1E0'])


class Grades(unittest.TestCase):
    def test_new_names_with_their_evidence(self):
        import name_evidence as tool
        cand = lambda name, grade, rate: dict(name=name, grade=grade, rate=rate, situation='x', yes=[], no=[], split=False)
        said = {'00401000': [cand(('cFoo', 'Go'), 'likely', 0.93)], '00402000': [cand(('cFoo', 'Stop'), 'open', 0.6)], '00403000': []}
        model = types.SimpleNamespace(state=lambda va, cs: '', candidates=lambda va, s: [cand(('cFoo', 'Go'), 'open', 0.7)])
        was, original._app = original._app, types.SimpleNamespace(d=types.SimpleNamespace(size=said), m=model, candidates=said.get, said={'00401000': [1]})
        try:
            rows = original.grades([('p', va, 'cFoo::Slot3', 'cFoo::' + n) for va, n in (('00401000', 'Go'), ('00402000', 'Stop'), ('00403000', 'Run'), ('00404000', 'None'))] +
                                   [('p', '00403000', 'cBar::Run', 'cFoo::Run')])
            self.assertEqual([r[3].split(':')[0] for r in rows], ['original name, likely 93%; without what readers say', 'open 60%', 'our own name'])
            self.assertIn('NOT the original', original.grades([('p', '00401000', 'cFoo::Slot3', 'cFoo::Other')])[0][3])
            self.assertEqual(tool.own('cFoo::Go'), ('cFoo', 'Go'))
        finally:
            original._app = was


class Ledger(unittest.TestCase):
    def test_rows(self):
        a = gate.ledger_rows('00401000 10 text  # ?F  src/a.cpp\n00401000 10 text  # ?F  src/b.cpp\n00402000 4 rdata  # x  src/a.cpp\n# c\n')
        self.assertEqual((a['text'], a['data']), ({('00401000', '10')}, {('00402000', '4')}))
        self.assertNotEqual(a['text'], gate.ledger_rows('00401000 11 text  # ?F  src/a.cpp\n')['text'])


class Results(unittest.TestCase):
    """What the code leaves in eax and st0 at the ret, against the declared result."""

    def states(self, code):
        try:
            import capstone  # noqa: F401
        except ImportError:
            self.skipTest('no capstone')
        data = bytes.fromhex(code)
        return ''.join(sorted(results.at_ret(types.SimpleNamespace(exe=types.SimpleNamespace(read=lambda a, n: data[a:a + n])), 0)))

    def test_states(self):
        for code, want in (('c20400', 'N'),                                 # ret 4
                           ('b001c3', '1'),                                 # mov al, 1
                           ('8b4108c3', '4'),                               # mov eax, [ecx+8]
                           ('8b442404894108c20400', 'U'),                   # mov eax, [esp+4]; mov [ecx+8], eax
                           ('8a442404884108c20400', 'u'),                   # the same with al
                           ('d94108c3', 'F'),                               # fld [ecx+8]
                           ('e800000000d95904d94108c3', 'F'),               # call; fstp [ecx+4]: the result of the call; fld [ecx+8]
                           ('e800000000c3', 'C'),
                           ('85c97403b001c3c3', '1N'),                      # test ecx, ecx; je; mov al, 1; ret; ret
                           ('ff20', 'J')):
            self.assertEqual(self.states(code), want, code)

    def test_tables(self):
        self.assertEqual(results.tables()['cIGZRadioStation'], [0x00ACC290])     # 0x00A92EC0 only looks like it
        self.assertNotIn('cISC4TrafficSource', results.tables())

    def test_verdict(self):
        for ret, states, word in (('void', '4', 'by-product'), ('void', '1', 'returns a value'), ('void', '4U', None), ('void', 'C', None), ('bool', 'N', 'nothing'), ('bool', 'U', 'nothing'),
                                  ('bool', 'u', 'or what it stores'), ('bool', '1U', None), ('bool', '4', None), ('bool', 'CU', None), ('bool', '1N', 'nothing'),
                                  ('float', '1', 'no x87'), ('float', 'F', None), ('int32_t', 'F', 'an x87'), ('int32_t', '1', 'only al'),
                                  ('uint8_t', '1', None), ('uint8_t', '4', 'wider'), ('int32_t', 'CN', 'nothing'), ('cIGZVariant *', '4', None), ('uint8_t', '14', None), ('SC4Percentage', 'U', None), ('cISC4Lot *', 'U', 'or what it stores')):
            got = results.verdict(ret, set(states))
            self.assertTrue(got is None if word is None else got and word in got, (ret, states, got))


if __name__ == '__main__':
    unittest.main()
