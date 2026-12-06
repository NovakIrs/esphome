"""Dump RT_STRING and RT_DIALOG resources of a PE file (no dependencies).

Usage: python pe_resources.py <file.exe|dll> [strings|dialogs] [lang id, default all]
"""
import struct
import sys


def sections(d):
    pe = struct.unpack_from('<I', d, 0x3C)[0]
    nsec = struct.unpack_from('<H', d, pe + 6)[0]
    opt = struct.unpack_from('<H', d, pe + 20)[0]
    base = pe + 24 + opt
    out = []
    for k in range(nsec):
        name, vsz, va, rsz, raw = struct.unpack_from('<8sIIII', d, base + 40 * k)
        out.append((name.rstrip(b'\0').decode(), va, vsz, raw))
    return out


def rva2off(secs, rva):
    for _, va, vsz, raw in secs:
        if va <= rva < va + vsz:
            return rva - va + raw
    raise ValueError(hex(rva))


def walk(d, rsrc_off, rsrc_rva, secs):
    """Yield (type, name, lang, data bytes)."""

    def entries(off):
        n1, n2 = struct.unpack_from('<HH', d, off + 12)
        for k in range(n1 + n2):
            nid, ptr = struct.unpack_from('<II', d, off + 16 + 8 * k)
            yield nid, ptr

    for t, p1 in entries(rsrc_off):
        for n, p2 in entries(rsrc_off + (p1 & 0x7FFFFFFF)):
            for lang, p3 in entries(rsrc_off + (p2 & 0x7FFFFFFF)):
                rva, size = struct.unpack_from('<II', d, rsrc_off + p3)
                o = rva2off(secs, rva)
                yield t, n, lang, d[o:o + size]


def strings(blob, block):
    pos = 0
    for k in range(16):
        n = struct.unpack_from('<H', blob, pos)[0]
        pos += 2
        if n:
            yield (block - 1) * 16 + k, blob[pos:pos + 2 * n].decode('utf-16-le')
        pos += 2 * n


def sz_or_ord(b, pos):
    if struct.unpack_from('<H', b, pos)[0] == 0xFFFF:
        return '#%d' % struct.unpack_from('<H', b, pos + 2)[0], pos + 4
    end = pos
    while b[end:end + 2] != b'\0\0':
        end += 2
    return b[pos:end].decode('utf-16-le'), end + 2


def dialog(b):
    """DLGTEMPLATEEX only (MFC); returns caption and [(id, class, text)]."""
    if struct.unpack_from('<HH', b, 0) != (1, 0xFFFF):
        return None, []
    style = struct.unpack_from('<I', b, 12)[0]
    cdit = struct.unpack_from('<H', b, 16)[0]
    pos = 26
    _, pos = sz_or_ord(b, pos)  # menu
    _, pos = sz_or_ord(b, pos)  # class
    cap, pos = sz_or_ord(b, pos)
    if style & 0x40:  # DS_SETFONT
        pos += 6
        _, pos = sz_or_ord(b, pos)
    items = []
    for _ in range(cdit):
        pos = (pos + 3) & ~3
        cid = struct.unpack_from('<I', b, pos + 20)[0]
        pos += 24
        cls, pos = sz_or_ord(b, pos)
        txt, pos = sz_or_ord(b, pos)
        extra = struct.unpack_from('<H', b, pos)[0]
        pos += 2 + extra
        items.append((cid, cls, txt))
    return cap, items


def main():
    d = open(sys.argv[1], 'rb').read()
    what = sys.argv[2] if len(sys.argv) > 2 else 'strings'
    want = int(sys.argv[3]) if len(sys.argv) > 3 else None
    secs = sections(d)
    rs = [s for s in secs if s[0] == '.rsrc'][0]
    for t, n, lang, blob in walk(d, rs[3], rs[1], secs):
        if want is not None and lang != want:
            continue
        if what == 'strings' and t == 6:
            for sid, s in strings(blob, n):
                print('%d\t%#x\t%d\t%s' % (sid, sid, lang, s.replace('\n', '\\n').replace('\r', '\\r')))
        elif what == 'dialogs' and t == 5:
            cap, items = dialog(blob)
            print('DIALOG %d lang %d "%s"' % (n, lang, cap))
            for cid, cls, txt in items:
                print('  %d\t%s\t%s' % (cid, cls, txt))


if __name__ == '__main__':
    main()
