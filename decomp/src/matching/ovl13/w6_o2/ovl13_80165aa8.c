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

extern s32 func_800341dc();
extern s32 func_80089d54();
extern s32 D_800c76b0;
void ovl13_80165aa8(void *arg0, s32 arg1, s32 arg2) {
    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0x80;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0B000700;
        (*(s32 *)(arg0)) |= 2;
        func_800341dc((*(s32 *)((s8 *)(arg0) + (0x208))), D_800c76b0);
        (*(u16 *)((s8 *)((*(s32 *)((s8 *)(arg0) + (0x208)))) + (4))) = 0x190U;
        (*(u16 *)((s8 *)((*(s32 *)((s8 *)(arg0) + (0x208)))) + (6))) = 0x190U;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0x3C;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0xBU;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x2B5))) != 0) {
            (*(u8 *)((s8 *)(arg0) + (0x2B5)))--;
            func_80089d54(arg0, arg1, arg2, 0x200);
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1F6))) != 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1F6)))--;
            (*(u16 *)((s8 *)((*(s32 *)((s8 *)(arg0) + (0x208)))) + (4))) += 0xA;
            (*(u16 *)((s8 *)((*(s32 *)((s8 *)(arg0) + (0x208)))) + (6))) += 0xA;
        } else {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case 2:
        break;
    }
}
