"""Generiše anotirani disasembler svih prepoznatih funkcija LD2410S aplikacije.
Izlaz: fw_disasm_functions.txt. Zahteva capstone i fw.bin (baza 0x08002C00)."""
import struct
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
d=open('fw.bin','rb').read(); B=0x08002C00
md=Cs(CS_ARCH_ARM,CS_MODE_THUMB)

def bl_targets():
    t=set()
    for i in range(0,len(d)-3,2):
        h1,h2=struct.unpack('<HH',d[i:i+4])
        if (h1&0xf800)==0xf000 and (h2&0xd000)==0xd000:
            for ins in md.disasm(d[i:i+4],B+i):
                if ins.mnemonic in ('bl','blx'):
                    try:
                        v=int(ins.op_str.lstrip('#'),16)
                        if B<=v<B+len(d): t.add(v&~1)
                    except: pass
    return t
def prologues():
    p=set()
    for i in range(0,len(d)-1,2):
        if (struct.unpack('<H',d[i:i+2])[0]&0xff00)==0xb500: p.add(B+i)
    return p

funcs=sorted(bl_targets()|prologues())

def dis_fn(a,maxn=600):
    out=[]; started=False
    for ins in md.disasm(d[a-B:a-B+maxn*4],a):
        s=f'{ins.address:08x}: {ins.mnemonic:7} {ins.op_str}'
        if ins.mnemonic.startswith('ldr') and '[pc' in ins.op_str:
            try:
                off=int(ins.op_str.split('#')[-1].rstrip(']'),16)
                la=((ins.address+4)&~3)+off
                v=struct.unpack('<I',d[la-B:la-B+4])[0]; s+=f'   ; =0x{v:08x}'
            except: pass
        out.append(s)
        if ins.mnemonic=='pop' and 'pc' in ins.op_str: break
        if ins.mnemonic in ('bx',) and 'lr' in ins.op_str: break
        if len(out)>=maxn: break
    return out

with open('fw_disasm_functions.txt','w') as f:
    f.write("LD2410S firmware V1.1.1 — anotirani disasembler prepoznatih funkcija\n")
    f.write("Baza aplikacije 0x08002C00. Generisano fwdis/gen_disasm (capstone, Thumb).\n")
    f.write(f"Ukupno prepoznatih funkcija: {len(funcs)}\n")
    f.write("Napomena: heuristika (BL ciljevi + push{{..,lr}} prolozi); moguci lazni pozitivi.\n")
    f.write("="*72+"\n\n")
    for a in funcs:
        f.write(f"----- func_{a:08x} -----\n")
        for line in dis_fn(a):
            f.write(line+"\n")
        f.write("\n")
print("generisano fw_disasm_functions.txt")
