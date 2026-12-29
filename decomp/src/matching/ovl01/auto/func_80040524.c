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

extern s32 func_80038a20();
extern s32 D_800e9028;
extern s32 D_800ebb94;
void func_80040524(void) {
    if (!((*(u16 *)((s8 *)(D_800ebb94) + (0x12))) & 3)) {
        func_80038a20((*(u16 *)((s8 *)(D_800ebb94) + (0x3A))) | 0x1C020000, (*(s16 *)((s8 *)(D_800ebb94) + (0x22))), &D_800e9028, D_800ebb94 + 0x2C);
    }
    (*(u16 *)((s8 *)(D_800ebb94) + (0x12))) = (u16) ((*(u16 *)((s8 *)(D_800ebb94) + (0x12))) + 1);
}
