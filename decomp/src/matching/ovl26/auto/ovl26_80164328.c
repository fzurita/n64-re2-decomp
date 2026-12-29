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

extern s32 func_80032bd8();
extern s32 func_80077d18();
void ovl26_80164328(void *arg0) {
    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1E2))) = 0xF0U;
        (*(s8 *)((s8 *)(arg0) + (0x2B6))) = 0;
        (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & ~0x400) | 4);
    }
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x50;
    (*(u16 *)((s8 *)(arg0) + (0x1E2))) = temp_v0;
    if ((s16) temp_v0 >= 0x281) {
        (*(u16 *)((s8 *)(arg0) + (0x1E2))) = 0x280U;
    }
    func_80032bd8(arg0, 0, 0);
    if ((*(s32 *)((s8 *)(arg0) + (0x2C))) >= (*(s16 *)((s8 *)(arg0) + (0x25E)))) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~8);
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF);
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x25E)));
        func_80077d18(0xA, arg0);
    }
}
