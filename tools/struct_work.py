"""struct: structural work on many files at once (docs/structural-review.md is the reading side).

    struct check [files] [--base REF]        do the changed sources (and all that include a changed header) still give the same
                                             objects? Compiles before and after; EQUAL, DIFFERENT, UNDECIDED or ERROR per file
    struct check --quick N [files]           for trying a form when a shared header changed: N of the sources it reaches, or only the
                                             named ones. A sample: never GOOD, exit code 3 when it shows no difference
    struct ratchet [files] [--base REF]      no rule may count higher in a touched file
    struct gate --shard S [--head REF]       only the shard's files, no new pragma, asm, volatile, include, line ending ...; no member
                                             or virtual function lost; lists what else the patch takes away, and declarations of
                                             virtual functions that the program contradicts (slot, name, bytes of arguments)
    struct verify --shard S [--by NAME]      gate, ratchet, check and ledger together, for a finished shard; writes a report
    struct gate|verify --pr [--by LOGIN] [--base BRANCH] [--shard F]
                                             the same for a contributor's clean-up pull request (CONTRIBUTING.md): the paths follow from fixed
                                             rules instead of a shard, and every new function name is listed with what is known about it.
                                             Compared with the commit where the branch left BRANCH (without it, the main branch of the remote)
    struct ledger [--base REF]               no function or data row of decompiled.txt lost
    struct register [--no-build] [--accept F] integrator only: rename in the name files what the sources renamed, build once
    struct deal NAME --out DIR [--type T ...] [--rule R ...] [--shards 3] [--size 40] [--folder game/] [--list F ...]
                [--skip F ...] [--include H ...]    disjoint shards with the linter's findings; --list and --skip take a
                                             source, a list of sources or another shard

--accept names a file with lines "<source> TAB <reason>": sources whose UNDECIDED a maintainer has looked at.
--base is a commit, HEAD without it. --jobs 2 compiles at once. --json prints one object. Exit codes: 0 good, 1 not, 2 usage, 3 sample.
A shard is a JSON file: files, headers, new (paths that may change or appear), includes, pragmas, may_rise {rule: number},
may_lose (types that may lose members or virtual functions; * for all), accepted_rises [{file, rule, to, reason}],
accepted {source: reason} (as --accept). With --pr only the last four count, never the paths.
"""
import argparse
import collections
import json
import os
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from structwork import gate, lost, objeq, original, register, trees, vslots  # noqa: E402

ORDER = ('ERROR', 'DIFFERENT', 'UNDECIDED', 'ACCEPTED', 'EQUAL')


def judged(r):
    """the verdict on one source; ACCEPTED: undecided, and a maintainer has said why it is harmless"""
    return 'ACCEPTED' if r.get('accepted') else r['verdict']


def say(s):
    print(s, file=sys.stderr, flush=True)


def show_check(res, limit=30):
    n = collections.Counter(judged(r) for r in res)
    out = ['objects: ' + ', '.join('%d %s' % (n[v], v) for v in ORDER if n[v]) if res else 'objects: no source to compare']
    for r in sorted(res, key=lambda r: ORDER.index(judged(r))):
        if r['verdict'] == 'EQUAL':
            break
        if limit <= 0:
            out.append('  ... (--json lists all)')
            break
        limit -= 1
        out.append('  %-9s %s' % (judged(r), r['path'][len('reconstruction/'):]))
        if r.get('accepted'):
            out.append('            accepted because: ' + r['accepted'])
        out += ['            ' + x for x in (r['diff'] + r['unsure'])[:4]]
    note = collections.Counter(x for r in res for x in r.get('note', ()))
    out += ['note, %d source%s: %s' % (n, 's' * (n > 1), x) for x, n in note.most_common(10)]
    new = {(n, va) for r in res for n, va in r.get('bind', {}).items()}     # each name once, however many sources use it
    ren, extra = {x for r in res for x in r.get('ren', ())}, sum(len(r.get('extra', ())) for r in res)
    out.append('functions compared: %d; linker names changed: %d (%d new for their address); unused inline copies more: %d' % (
        sum(r.get('functions', 0) for r in res), len(ren), len(new), extra))
    if new:
        out.append('names that are new for their address (the bytes cannot tell whether they are right):')
        out += ['  %08X %s' % (va, n[:110]) for n, va in sorted(new, key=lambda x: (x[1], x[0]))[:40]] + ['  ... %d in all' % len(new)] * (len(new) > 40)
    ask = sorted({(va, n) for r in res for n, va in r.get('unbound', {}).items()})
    if ask:
        out.append('LINK: %d names the linker has to find are in no name file. `struct register` writes them; without it the program does not link:' % len(ask))
        out += ['  %08X %s' % (va, n[:110]) for va, n in ask[:40]] + ['  ... %d in all' % len(ask)] * (len(ask) > 40)
    return out


def paths(args):
    """the files named by shards (.json), by lists (one per line) or directly"""
    out = []
    for f in args:
        if f.endswith('.json'):
            with open(f) as h:
                out += json.load(h)['files']
        elif os.path.isfile(f) and not trees.is_source(f):
            with open(f) as h:
                out += [x.strip() for x in h if x.strip()]
        else:
            out.append(f)
    return out


def slim(r):
    return {k: r[k] for k in ('path', 'verdict', 'diff', 'unsure', 'note', 'functions', 'unplaced', 'extra', 'ren', 'bind', 'unbound', 'accepted') if k in r}


def accept(res, shard, rows):
    """Write the reasons of `shard` and of the rows of --accept, {path: reason}, into the UNDECIDED results they stand for. At least one
    function must have been compared. A source of which the build places nothing has none: there only a row of --accept counts."""
    for r in res:
        if r['verdict'] != 'UNDECIDED':
            continue
        why = rows.get(r['path'], '').strip() or (shard.get(r['path'], '').strip() if not r.get('unplaced') else '')
        if r.get('unplaced') and not why:
            r['unsure'].insert(0, 'nothing of this object is placed, so nothing could be compared: only a row with a reason in the file of --accept takes it')
        elif why and (r.get('functions') or r.get('unplaced')):
            r['accepted'] = why
        elif r['path'] in rows or r['path'] in shard:
            r['unsure'].append('cannot be accepted: ' + ('no function of it was compared' if why else 'the reason is missing'))


def main(argv):
    p = argparse.ArgumentParser(prog='struct', description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('command', choices='check ratchet gate verify ledger register deal'.split())
    p.add_argument('files', nargs='*', help='check, ratchet: only these files; deal: the name of the shards')
    for o, d, h in (('--base', None, 'compare with this commit (HEAD); with --pr: the branch that the pull request is for'),
                    ('--head', None, 'gate: look at this commit, not at the working tree'),
                    ('--shard', None, 'gate, verify: the JSON file of the shard'),
                    ('--by', '', 'gate, verify: who did the work; with --pr the login of its author'),
                    ('--out', None, 'deal: the folder for the shards'),
                    ('--accept', None, 'file with lines "<source> TAB <reason>" for UNDECIDED sources that a maintainer has looked at'),
                    ('--folder', '', 'deal: only sources below this folder')):
        p.add_argument(o, default=d, help=h)
    for o, h in (('--type', 'deal: sources that declare this type'), ('--rule', 'deal: sources with findings of this rule'), ('--include', 'deal: a header the shard may include'),
                 ('--skip', 'deal: leave out this source, list or shard'), ('--list', 'deal: this source, list or shard')):
        p.add_argument(o, action='append', default=[], help=h + '; more than once is fine')
    for o, d, h in (('--jobs', 2, 'compiles at once (%(default)s)'), ('--shards', 3, 'deal: how many shards (%(default)s)'), ('--size', 40, 'deal: files in one shard (%(default)s)'),
                    ('--quick', 0, 'check: only a sample of so many sources, never GOOD')):
        p.add_argument(o, type=int, default=d, help=h)
    for o, h in (('--json', 'print one JSON object'), ('--no-build', 'register: write the name files, do not build'), ('--keep', 'check, verify, register: keep the compiled objects'),
                 ('--pr', "gate, verify: a contributor's clean-up pull request instead of a shard")):
        p.add_argument(o, action='store_true', help=h)
    a = p.parse_args(argv)
    t0, d, out, ok = time.time(), {}, [], True
    shard = {}
    if a.shard:
        with open(a.shard) as f:
            shard = json.load(f)
    c, bad, stop = a.command, [], []                          # stop: why the objects are not compared
    if a.pr:
        if c not in ('gate', 'verify'):
            p.error('--pr is for gate and verify')
        a.base = gate.fork_point(a.base, a.head)
        shard, bad = gate.contribution(a.base, a.head, a.by, shard)
        n = [len(shard[k]) for k in ('files', 'headers', 'new')]
        old = gate.behind(a.base, a.head)
        if old:
            out.append('BASE TOO OLD: %s is %d commits behind %s, where this branch left main. What others did in between counts as part of the pull request: leave --base out, or update that branch.' % (
                a.base[:9], old[1], old[0][:9]))
        out.append('pull request against %s: %d sources, %d shared headers, %d new files' % (a.base[:9], *n))
        if not sum(n) and not bad:
            p.error('nothing differs from %s' % a.base[:9])
        if bad:                                                # other files than such a pull request may have: nothing else is worth the time
            d.update(ok=False, command=c, refused=bad)
            if not old:
                out.insert(0, 'REFUSED, files below. If they are not your changes, the main branch known here is too old: git fetch, or name the right branch with --base')
            out += ['REFUSED:'] + ['  ' + x for x in lost.grouped(bad)]
            print(json.dumps(d) if a.json else '\n'.join(out + ['NOT GOOD']))
            return 1
    a.base = a.base or shard.get('base') or 'HEAD'
    if c in ('gate', 'verify') and not shard:
        p.error('--shard or --pr is needed')
    if a.quick and (c != 'check' or a.quick < 0):
        p.error('--quick N is for check only: verify and register need every source')
    if c in ('verify', 'register') and a.files:
        p.error('%s always looks at every change' % c)
    if c in ('gate', 'verify'):
        good, more = gate.gate(a.base, a.head, shard)
        bad += more
        d['gate'] = {'files': len(good), 'refused': bad}
        d['lost'] = gate.taken(a.base, a.head, None, shard, a.jobs)
        bad += [(p, w + ' (if that is wanted, name the type in `may_lose` of the shard)') for p, w in d['lost'].pop('refused')]
        ok = not bad
        stop += ['the gate refuses something'] * bool(bad)
        out += ['gate: %d files fine to look at, %d refusals' % (len(good), len(bad))] + ['  ' + x for x in lost.grouped(bad)]
        out += lost.show(d['lost']) + original.show(d['lost']['names']) + vslots.show(d['lost']['slots'])
    if c in ('ratchet', 'verify'):
        ch = [x for s, x in trees.scope(a.base, a.files)[0] if s != 'D']
        worse, total, issues, unread = gate.ratchet(a.base, ch, shard)
        ok = ok and not any(w[4] for w in worse) and not unread
        stop += ['a rule counts higher'] * any(w[4] for w in worse) + ['a file is NOT SCANNED'] * bool(unread)
        d['ratchet'] = {'worse': worse, 'rules': total, 'not_scanned': unread}
        d['issues'] = issues
        out.append('ratchet: %d files; occurrences %d, before %d (each repeat counts, candidates too)' % (
            len(ch), sum(v[1] for v in total.values()), sum(v[0] for v in total.values())))
        out.append('  issues, as `review history` counts them: %d, before %d (a repeat in one function once, decl-unused once per file, no candidates)' % issues[::-1])
        out += ['  %-20s %5d -> %d' % (r, x, y) for r, (x, y) in sorted(total.items()) if x != y]
        out += ['  %s %s: %d, before %d (%s)%s' % ('HIGHER' if w[4] else 'ACCEPTED' if w[5] else 'candidate', w[1], w[3], w[2], w[0], ''.join(
            ['\n    accepted because: %s' % w[5]] * bool(w[5]) + ['\n    now:    %s\n    before: %s' % (q[:150], o[:150] or '(nothing like it)') for q, o in w[6] if w[4] or w[5]]))
                for w in sorted(worse, key=lambda w: (not w[4], not w[5]))[:40]]
        out += ['  NOT SCANNED %s: %s. Its counts mean nothing.' % x for x in unread]
        if any(w[4] for w in worse):
            out.append('  If the code did the same before and the linter only sees it better now, a person may accept that: `accepted_rises` in the shard,')
            out.append('  [{"file": ..., "rule": ..., "to": the new count, "reason": ...}]')
    if c in ('check', 'verify', 'register') and ok:
        only = trees.sample(a.base, a.files, a.quick) if a.quick else None
        ch, res = trees.check(a.base, a.files, a.jobs, a.keep, say, {'verify': 'keep', 'register': 'use'}.get(c), only)
        if a.files and not only:
            named = {os.path.relpath(os.path.abspath(f), trees.ROOT).replace(os.sep, '/') for f in a.files}
            same = named - {p for _, p in ch}
            out += ['%d of the files do not differ from %s and were not compared: %s' % (len(same), a.base[:12], ' '.join(sorted(same)[:3]))] * bool(same)
        rows = {}
        if a.accept:
            with open(a.accept) as f:
                rows = {p: why for p, _, why in (x.rstrip('\n').partition('\t') for x in f if x.strip())}
        accept(res, shard.get('accepted', {}), rows)
        ok = all(r['verdict'] == 'EQUAL' or r.get('accepted') for r in res)
        d['accepted'] = {r['path']: r['accepted'] for r in res if r.get('accepted')}
        d['check'] = [slim(r) for r in res]
        out += show_check(res)
        d['names'] = [x for x in original.compare(original.from_objects(res, objeq.Names())) if x[1] not in {y[1] for y in d.get('lost', {}).get('names', ())}]
        out += original.show(d['names'])
        if a.pr:
            d['grades'] = original.grades(original.from_objects(res, objeq.Names()))
            out += original.show_grades(d['grades'])
        if only:
            d['sample'] = {'compared': len(only[1]), 'of': only[2]}
        elif c != 'register':                                # which looks itself, and builds
            notes, used = register.link_notes(res, a.jobs)
            d['used_elsewhere'] = register.short(used)
            out += notes + ['EQUAL is about these objects. It does not prove that the program links: only the full build does (register).']
    elif c in ('verify', 'register'):
        out.append('objects: not compared, this comes first: ' + ', '.join(stop))
    if c in ('ledger', 'verify'):
        rows = gate.ledger(a.base)
        ok = ok and not any(v[2] for v in rows.values())
        d['ledger'] = {k: v for k, v in rows.items()}
        out += ['ledger, %s: %d rows, before %d; lost %d%s, new %d' % (
            k, v[1], v[0], len(v[2]), ' ' + ' '.join(x[0] for x in v[2][:10]) if v[2] else '', len(v[3])) for k, v in rows.items()]
    if c == 'register':
        for x in out:
            say(x)
        out = []
        ok = ok and register.run(a.base, res, a.jobs, not a.no_build, say)
    if c == 'deal':
        if len(a.files) != 1 or not a.out or not (a.type or a.rule or a.list):
            p.error('deal NAME --out DIR and --type, --rule or --list')
        shards, n = gate.deal(a.type, a.rule, a.shards, a.size, paths(a.skip), a.folder, a.include, paths(a.list))
        d['shards'] = [{'path': q, 'files': len(s['files']), 'findings': sum(map(len, s['findings'].values()))}
                       for q, s in zip(gate.write(shards, a.out, a.files[0]), shards)]
        out += ['%d files qualify, %d dealt' % (n, sum(x['files'] for x in d['shards']))] + [
            '  %(path)s: %(files)d files, %(findings)d findings' % x for x in d['shards']]
    clean = ok
    if a.quick:                                              # whatever it saw, it did not see everything
        ok = False
        out.append('SAMPLE ONLY: %(compared)d of the %(of)d sources that the change reaches. This proves nothing for the others: `check` without --quick, or verify, compares all.' % d['sample'])
    d.update(ok=ok, seconds=round(time.time() - t0, 1), command=c)
    if c == 'verify':
        stem = a.shard[:-5] if a.shard else os.path.join(trees.ROOT, '.local', 'structural', 'pr')
        os.makedirs(os.path.dirname(os.path.abspath(stem)), exist_ok=True)
        rep = stem + '.verify.json'
        with open(rep, 'w', newline='\n') as f:
            json.dump(dict(d, by=a.by), f, indent=1)
        with open(stem + '.runs.tsv', 'a', newline='\n') as f:
            f.write('\t'.join(map(str, (time.strftime('%Y-%m-%d %H:%M:%S'), a.by, ok, d['seconds'], d['gate']['files'], len(d['gate']['refused']),
                                        sum(w[4] for w in worse)) + tuple(sum(r['verdict'] == v for r in d.get('check', ())) for v in ORDER if v != 'ACCEPTED'))) + '\n')
        out.append('report: %s' % rep)
    print(json.dumps(d) if a.json else '\n'.join(out + ['%s (%.0f s)' % ('GOOD' if ok else 'NOT GOOD' if not a.quick else 'SAMPLE without a difference, NOT GOOD yet' if clean else 'SAMPLE, NOT GOOD', d['seconds'])]))
    return 0 if ok else 3 if a.quick and clean else 1


if __name__ == '__main__':
    try:
        sys.exit(main(sys.argv[1:]))
    except trees.Fail as e:
        print('error: %s' % e)
        sys.exit(1)
