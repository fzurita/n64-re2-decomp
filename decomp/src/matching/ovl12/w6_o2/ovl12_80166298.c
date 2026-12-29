typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

extern s32 func_80033604();
extern void ovl12_80165b38();
extern void ovl12_80166980();
void ovl12_80166298(void *arg0) {
    u32 i;
    s32 off;
    s32 val;

    ovl12_80165b38();
    i = 0;
    val = 0x3F203F;
    off = 0;
    do {
        i += 1;
        (*(s32 *)((s8 *)(((*(s32 *)((s8 *)(arg0) + (0x234))) + off)) + (0x60))) = val;
        off += 0x178;
    } while (i < 0x11U);
    (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0x14;
    (*(s8 *)((s8 *)(arg0) + (0x207))) = 0;
    ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
    ovl12_80166980(arg0, func_80033604() & 0xF, 0xC);
    ovl12_80166980(arg0, 1, 0xC);
}
