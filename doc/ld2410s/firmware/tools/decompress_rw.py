"""Raspakuje inicijalnu RW sekciju (ARM scatter-load) emulacijom rutine iz firmware-a.
Upotreba: python decompress_rw.py "HLK-LD2410S(new_1.1.1).bin"  -> rw.bin (0x20000000..0x20000288)"""
import sys
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB
from unicorn.arm_const import *
d = open(sys.argv[1], 'rb').read(); B = 0x08002C00
mu = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
mu.mem_map(0x08000000, 0x20000); mu.mem_write(B, d)
mu.mem_map(0x20000000, 0x10000)
mu.reg_write(UC_ARM_REG_SP, 0x2000F000)
mu.reg_write(UC_ARM_REG_R0, 0x0800F228)   # src (komprimovano)
mu.reg_write(UC_ARM_REG_R1, 0x20000000)   # dst
mu.reg_write(UC_ARM_REG_R2, 0x288)        # velicina
mu.reg_write(UC_ARM_REG_LR, 0x08000001)
try: mu.emu_start(0x080036F0 | 1, 0x08000000, count=200000)
except Exception: pass
open('rw.bin', 'wb').write(bytes(mu.mem_read(0x20000000, 0x288)))
print('rw.bin zapisan')
