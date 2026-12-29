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
extern s32 func_80038a20();
extern s32 D_800ebb94;
void func_8003c260(void) {
    func_80038a20(((*(u8 *)((s8 *)(D_800ebb94) + (2))) << 0x10) | 0x09000800, (func_80033604() & 0xFF) * 0x10, (*(s32 *)((s8 *)(D_800ebb94) + (0x6C))), D_800ebb94 + 0x2C);
    func_80038a20((((*(u8 *)((s8 *)(D_800ebb94) + (2))) + 1) << 0x10) | 0x09001000, (func_80033604() & 0xFF) * 0x10, (*(s32 *)((s8 *)(D_800ebb94) + (0x6C))), D_800ebb94 + 0x2C);
    func_80038a20((((*(u8 *)((s8 *)(D_800ebb94) + (2))) + 2) << 0x10) | 0x09000C00, (func_80033604() & 0xFF) * 0x10, (*(s32 *)((s8 *)(D_800ebb94) + (0x6C))), D_800ebb94 + 0x2C);
    (*(s8 *)(D_800ebb94)) = 0x2A;
}
