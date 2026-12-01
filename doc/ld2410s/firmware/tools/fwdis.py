from capstone import *
import struct,sys
d=open('fw.bin','rb').read(); B=0x08002C00
md=Cs(CS_ARCH_ARM,CS_MODE_THUMB); md.detail=False
def dis(a,n=60):
    out=[]
    for ins in md.disasm(d[a-B:a-B+n*4],a):
        s=f'{ins.address:08x}: {ins.mnemonic} {ins.op_str}'
        if ins.mnemonic.startswith('ldr') and '[pc' in ins.op_str:
            try:
                off=int(ins.op_str.split('#')[-1].rstrip(']'),16)
                la=((ins.address+4)&~3)+off
                v=struct.unpack('<I',d[la-B:la-B+4])[0]; s+=f'   ; =0x{v:08x}'
            except: pass
        out.append(s)
        if len(out)>=n: break
    print('\n'.join(out))
def lit_refs(lo,hi):
    # find literal pool words in [lo,hi)
    r=[]
    for i in range(0,len(d)-3,4):
        v=struct.unpack('<I',d[i:i+4])[0]
        if lo<=v<hi: r.append((B+i,v))
    return r
def fstart(a):
    a&=~1
    while a>B:
        a-=2
        h=struct.unpack('<H',d[a-B:a-B+2])[0]
        if (h&0xff00)==0xb500: return a
def funcs():
    # all bl targets
    t=set()
    for i in range(0,len(d)-3,2):
        h1,h2=struct.unpack('<HH',d[i:i+4])
        if (h1&0xf800)==0xf000 and (h2&0xd000)==0xd000:
            for ins in md.disasm(d[i:i+4],B+i):
                if ins.mnemonic=='bl':
                    v=int(ins.op_str.lstrip('#'),16)
                    if B<=v<B+len(d): t.add(v)
    return sorted(t)
def callers(tgt):
    r=[]
    for i in range(0,len(d)-3,2):
        h1,h2=struct.unpack('<HH',d[i:i+4])
        if (h1&0xf800)==0xf000 and (h2&0xd000)==0xd000:
            for ins in md.disasm(d[i:i+4],B+i):
                if ins.mnemonic=='bl' and int(ins.op_str.lstrip('#'),16)==tgt: r.append(B+i)
    return r
def dfun(a,maxn=400):
    out=[]
    for ins in md.disasm(d[a-B:a-B+maxn*4],a):
        s=f'{ins.address:08x}: {ins.mnemonic} {ins.op_str}'
        if ins.mnemonic.startswith('ldr') and '[pc' in ins.op_str:
            off=int(ins.op_str.split('#')[-1].rstrip(']'),16)
            la=((ins.address+4)&~3)+off
            v=struct.unpack('<I',d[la-B:la-B+4])[0]; s+=f'   ; =0x{v:08x}'
        out.append(s)
        if ins.mnemonic=='pop' and 'pc' in ins.op_str: break
        if len(out)>=maxn: break
    print('\n'.join(out))

def users(val):
    res={}
    for i in range(0,len(d)-1,2):
        h=struct.unpack('<H',d[i:i+2])[0]
        if (h&0xf800)==0x4800:  # ldr rX,[pc,#imm]
            la=((B+i+4)&~3)+(h&0xff)*4
            if la-B+4<=len(d) and struct.unpack('<I',d[la-B:la-B+4])[0]==val:
                f=fstart(B+i); res.setdefault(f,[]).append(B+i)
    return res
if __name__=='__main__':
    exec(sys.argv[1])
