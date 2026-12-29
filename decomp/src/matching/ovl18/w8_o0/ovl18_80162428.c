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
extern s32 func_80089d54();
extern s32 ovl18_80162b9c();
extern s32 ovl18_80162c90();
void ovl18_80162428(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0x28;
        (*(s8 *)((s8 *)(arg0) + (0x2BE))) = 1;
        (*(s32 *)(arg0)) |= 2;
    }
    func_80032bd8(arg0, 0, 0);
    if ((*(s16 *)((s8 *)(arg0) + (0x1E2))) < 0x320) {
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) += 0x28;
    } else {
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0x320;
    }
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0xFF;
    temp_v0 = ovl18_80162c90(arg0);
    if (temp_v0 != 0) {
        (*(s8 *)((s8 *)(arg0) + (0x26F))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2BE))) = 0;
        (*(s32 *)(arg0)) = ((*(s32 *)(arg0)) & ~2) | 0x04000000;
        if (temp_v0 < 0) {
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = temp_v0 + 0xA;
            (*(s8 *)((s8 *)(arg0) + (5))) = 4;
            ovl18_80162b9c(arg0, 0, 0x82);
            (*(s32 *)(arg0)) |= 0x400;
        } else {
            (*(s8 *)((s8 *)(arg0) + (5))) = 1;
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = (*(s16 *)((s8 *)(arg0) + (0x25E)));
            (*(s32 *)(arg0)) &= ~0x400;
        }
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
    func_80089d54(arg0, arg1, arg2, 0x400);
}
