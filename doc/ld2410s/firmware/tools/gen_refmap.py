"""Generates a machine-readable reference: command table (dispatcher) + RAM map.
Source: rw.bin (unpacked RW section) + addresses confirmed by hand in the analysis."""
import struct
rw=open('rw.bin','rb').read()  # base 0x20000000

print("# LD2410S — command and memory reference (from the analysis of firmware V1.1.1)\n")
print("## Command dispatcher table (RAM 0x20000150, 12B entries: cmd,u32 handler,u32 0)\n")
o=0x150; rows=[]
while o<0x240:
    c,h,x=struct.unpack('<III',rw[o:o+12]);
    if c==0 and h==0 and x==0: break
    rows.append((c,h)); o+=12
names={0xff:'Enable config',0xfe:'End config',0x00:'Read FW version',0x10:'Write serial',
0x11:'Read serial',0x09:'Auto-threshold',0x7a:'Switch output mode',0x70:'Write params(generic)',
0x71:'Read params(generic)',0x72:'Write thr state 0 (trigger)',0x73:'Read thr state 0 (trigger)',
0x74:'Write thr state 1 (undoc)',0x75:'Read thr state 1 (undoc)',0x76:'Write thr state 2 (hold)',
0x77:'Read thr state 2 (hold)',0x78:'Write thr state 3 (undoc)',0x79:'Read thr state 3 (undoc)',
0x01:'SPI radar reg write+verify (undoc)',0x02:'SPI radar reg bulk read (undoc)',
0x12:'Write 3 eng params 0x200016F0 (undoc)'}
for c,h in rows:
    print(f"| 0x{c:04X} | 0x{h:08X} | {names.get(c,'?')} |")
print("\n## Second table (RAM 0x20000240, IAP): id,u32 0,u32 handler\n")
o=0x240
while o<0x288:
    i,z,h=struct.unpack('<III',rw[o:o+12])
    if i==0 and h==0: break
    n={0x60:'IAP ready query',0x61:'IAP read flag word 0x0800F400',0x64:'IAP finalize: erase 0x0800F400 + param flash, SYSRESETREQ',0x65:'IAP read chip UID 0x1FFF0E00'}.get(i,'?')
    print(f"| 0x{i:02X} | 0x{h:08X} | {n} |"); o+=12

print("\n## Factory thresholds (0x200000F0, 4 rows x16, dB)\n")
row_use={0:'array 0x74 (state 1)',1:'array 0x76 (state 2, hold)',2:'array 0x78 (state 3)',3:'array 0x72 (state 0, trigger)'}
for r in range(4):
    row=list(rw[0xF0+r*16:0xF0+r*16+16]); print(f"row{r} -> {row_use[r]}: {row}")

print("\n## Key RAM/flash addresses\n")
for a,desc in [
 (0x200000D8,'cfg: +0 state, +2 period, +4 N, +6 maxGate, +8 minGate'),(0x200000F0,'factory thresholds 4x16'),
 (0x20000150,'command dispatcher table'),(0x20000240,'IAP table'),
 (0x20000D3C,'active thresholds per gate (u8 dB)'),(0x20000EDC,'MTI background complex float x16'),
 (0x2000099C,'raw chirps int16 I/Q'),(0x20001270,'averaged complex bins'),
 (0x200012F0,'energy E[16] float'),(0x20000C8C,'output structure'),
 (0x2000149C,'working structure 0x5C B (in flash): array 0x72 / state 0'),(0x200014AC,'array 0x74 / state 1'),
 (0x200014BC,'array 0x76 / state 2 (hold)'),(0x200014CC,'array 0x78 / state 3'),
 (0x200014DC,'parameters 0x70 (p6,p7,p5,p1,p10,p11,p12,p2,p3,p4,p8,p9,p13)'),
 (0x200002CC,'history of 16 frames x16 gates (state 3, calibration)'),(0x20000C0A,'hold timer (frames)'),
 (0x20000C0C,'state 3 counter'),(0x20000CD4,'report type (0x7A; 3 = calibration)'),
 (0x200015D0,'SPI driver context (radar)'),(0x20001640,'write/read callback pair for 0x01/0x02'),
 (0x20001648,'RX error flag'),(0x200016FC,'IDLE flag'),(0x20001708,'RX buffer 128B'),
 (0x20001788,'RX write index (+128 from the buffer!)'),(0x2000164B,'UART TX buffer'),
 (0x200016F0,'3 eng parameters (cmd 0x12)'),
 (0x0800ED58,'flash descriptor: write_fn=0x0800ABC0, read_fn=0x0800AB64'),
 (0x0800F400,'IAP flash page'),(0x0800F800,'param flash: length (0x5C), data from 0x0800F804, 7 pages x128B'),
 (0x0800FB80,'serial number: length, data from 0x0800FB84'),
 (0x0800B4BC,'SYSRESETREQ (called by cmd 0x64)'),(0x08002C00,'application base')]:
    print(f"0x{a:08X}  {desc}")
