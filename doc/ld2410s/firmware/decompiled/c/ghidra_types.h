// Types and helper macros used by Ghidra's decompiler output (ld2410s_fw_v1.1.1.c).
// Only for reading: the decompiled file is pseudo-C and is not meant to compile.
#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef uint8_t byte;
typedef int8_t sbyte;
typedef uint16_t ushort;
typedef uint32_t uint;
typedef int64_t longlong;
typedef uint64_t ulonglong;

// "undefinedN": N bytes whose type Ghidra could not work out.
typedef uint8_t undefined;
typedef uint8_t undefined1;
typedef uint16_t undefined2;
typedef uint32_t undefined3;  // 3 bytes in Ghidra; widened here
typedef uint32_t undefined4;
typedef uint64_t undefined8;
typedef void code;  // code pointer target

// CONCATab(x, y): x (a bytes) in the high part, y (b bytes) in the low part.
#define CONCAT11(x, y) ((ushort) (((uint) (byte) (x) << 8) | (byte) (y)))
#define CONCAT22(x, y) ((uint) (((uint) (ushort) (x) << 16) | (ushort) (y)))
#define CONCAT31(x, y) ((uint) (((uint) (x) << 8) | (byte) (y)))
#define CONCAT44(x, y) ((ulonglong) (((ulonglong) (uint) (x) << 32) | (uint) (y)))
// SUBab(x, c): b bytes of x starting at byte c.
#define SUB84(x, c) ((uint) ((ulonglong) (x) >> ((c) * 8)))
// Flag helpers: unsigned carry / signed borrow of a 4-byte add / sub.
#define CARRY4(a, b) ((uint) (a) + (uint) (b) < (uint) (a))
#define SBORROW4(a, b) ((((a) ^ (b)) & ((a) ^ ((a) - (b)))) < 0)

void DataSynchronizationBarrier(int option);  // DSB instruction
void halt_baddata(void);                      // Ghidra hit bytes it could not decode
