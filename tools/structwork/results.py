"""Does the program return what a header of an interface says?

    python tools/structwork/results.py Interface [Interface ...]        (reconstruction/include/Interface.h)

The vtables are those of classes that implement the interface (interface_tables.tsv). A vtable that only looks alike proves nothing: an interface that is
not in that list is "not compared". Popped bytes that differ from the declared arguments are reported too (0087A610 only seems to pop nothing: exit() does not return). At every ret of the functions it looks at eax and st0:
  N  eax is never written on the way        C  a call was the last to leave something in eax     J  the function ends in a jump through a table
  4 2 1  the last write to eax is that many bytes wide and nothing has read it since: a result
  U u    the last write (U 4 bytes, u fewer) was for something else, the function has read it since
  F  a value stays on the x87 stack
A finding contradicts the declared result; one that says look or stores needs a look at the code: 00604DC0 fills eax with seven bits of a byte and its callers test al, 0092B9BB jumps to an assignment of a pointer
whose eax nobody uses, 00459530 returns the number it has just counted up. What says nothing is not reported: a bool that fills all of eax (cl does that for !!x), a result by
value (the address of the hidden argument is in eax), C and J alone.
What it cannot see: const, signed or unsigned, and which of the 4-byte types a value has: int32_t GetUserData() was a pointer (0x0040CE60) and is not reported."""
import os
import re
import sys

if __name__ == '__main__':
    sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from structwork import vslots  # noqa: E402

WIDTH = {'eax': 4, 'ax': 2, 'al': 1, 'ah': 1}


def at_ret(prog, va, limit=60000):
    """the letters above for one function"""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    out, seen, todo = set(), set(), [(va, 'N', 0)]
    while todo and len(seen) < limit:
        a, eax, x87 = todo.pop()
        while (a, eax, x87) not in seen:
            seen.add((a, eax, x87))
            i = next(md.disasm(prog.exe.read(a, 16), a), None)
            if i is None or i.mnemonic == 'int3':
                break
            op = i.mnemonic
            if op.startswith('ret'):
                out.add('F' if x87 > 0 else eax)
                break
            if op[0] == 'j':
                if i.operands[0].type != capstone.x86.X86_OP_IMM:
                    out.add('J')
                    break
                if op == 'jmp':
                    a = i.operands[0].imm
                    continue
                todo.append((i.operands[0].imm, eax, x87))
            elif op == 'call':
                eax, x87 = 'C', 0
            else:
                if re.match(r'f(ld(?!cw|env)|ild)', op):
                    x87 += 1
                elif re.match(r'f\w*p$|fu?compp', op):
                    x87 = max(0, x87 - (2 if op.endswith('pp') else 1))              # may pop the result of a call
                read, written = ([i.reg_name(r) for r in x] for x in i.regs_access())
                parts = i.op_str.split(', ')
                own = op in ('xor', 'sub') and parts[0] == parts[-1] or op in ('neg', 'sbb') or op in ('or', 'and') and \
                    i.operands[-1].type == capstone.x86.X86_OP_IMM                       # makes a result, does not use one
                if eax in ('4', '2', '1') and not own and any(r in WIDTH for r in read):
                    eax = 'U' if eax == '4' else 'u'
                wide = [WIDTH[r] for r in written if r in WIDTH]
                if wide and op != 'cdq':
                    eax = str(max(wide))
            a += i.size
    return out


def verdict(ret, states):
    """what is wrong with the declared result, or None"""
    ret, sure = re.sub(r'\b(virtual|const)\b ?', '', ret).strip(), states - set('CJ')
    if not sure:
        return None
    if ret == 'void':
        if sure & set('NUu'):
            return None
        return 'leaves a value in eax, a result or a by-product: look' if '4' in sure else 'returns a value'
    if ret in ('float', 'double', 'long double'):
        return None if 'F' in states else 'no x87 result'
    if 'F' in states:
        return 'an x87 result'
    if re.match(r'(?:std::|SC4|c[A-Z])[\w:<> ,*]*$', ret) and not ret.endswith('*'):      # by value
        return None
    if 'N' in states or states <= set('NUu'):
        return 'returns nothing' if 'N' in states or ret == 'bool' and 'U' in states else 'returns nothing, or what it stores'
    narrow = ret in ('char', 'int8_t', 'uint8_t', 'signed char', 'unsigned char')
    if narrow and '4' in states and '1' not in states:
        return 'fills all of eax, wider than the declared result: look'
    if states == {'1'} and ret != 'bool' and not narrow:
        return 'only al is a result'
    return None


def tables():
    """{interface: vtables of the classes that implement it}"""
    out = {}
    with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'interface_tables.tsv'), encoding='utf-8') as h:
        for line in h:
            part = line.rstrip('\n').split('\t')
            if len(part) == 3 and part[0] != 'interface':
                out.setdefault(part[0], []).extend(int(t, 16) for t in part[1].split())
    return out


def check(view, src, name, prog):
    """[(slot, declaration, address, states, verdict)], functions looked at"""
    table, own, _, whole = view.layout(src, name)
    if not whole:
        return [], 0
    fit = tables().get(name, [])
    out, n = [], 0
    for i in sorted(own):
        for va in sorted({prog.at(t, i) for t in fit} - {None, vslots.PURE}) if table[i] and i > 2 else ():
            n += 1
            states, pops, args = at_ret(prog, va), prog.pops(va), view.pops(table[i])
            bad = 'pops %d bytes, declared %d' % (pops, args) if None not in (pops, args) and pops != args else verdict(table[i].ret, states)
            if bad:
                out.append((i, '%s %s' % (table[i].ret, table[i].name), va, ''.join(sorted(states)), bad))
    return out, n


def main(names):
    root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    prog, cache, bad = vslots.Program(root), {}, 0
    if prog.exe is None:
        print('work/reference.exe or capstone is missing')
        return 5

    def read(p):
        try:
            with open(os.path.join(root, p), encoding='latin-1') as h:
                return h.read()
        except OSError:
            return None
    for name in names:
        view = vslots.View('reconstruction/include/%s.h' % name, read, cache)
        if name not in view.files[0].types:
            print('%s: no such class in its header' % name)
            continue
        found, n = check(view, view.files[0], name, prog)
        bad += len(found)
        print('%s: %d functions, %d contradict' % (name, n, len(found)) if name in tables() else '%s: not compared, no vtable is known' % name)
        for i, decl, va, states, what in found:
            print('  slot %d  %s  %08X  %s  %s' % (i, decl, va, states, what))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]) if sys.argv[1:] else (print(__doc__), 2)[1])
