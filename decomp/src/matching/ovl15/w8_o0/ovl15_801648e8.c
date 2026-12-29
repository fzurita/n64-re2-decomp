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

typedef struct {
    u8 pad[0x19A3C];
    s32 unk19A3C;
} S_800c76b0;

extern s16 func_80032d14();
extern s32 func_80032ef4();
extern s32 func_80052d10();
extern f32 func_80077adc();
extern s32 func_80089d54();
extern s32 ovl15_80164e5c();
extern S_800c76b0 D_800c76b0;
void ovl15_801648e8(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;
    void *temp_s1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s1 = (*(s32 **)((s8 *)(arg0) + (0x250)));
    switch (temp_v1) {
    case 0:
        func_80077adc(0x04030001, (u8 *)arg0 + 0x28);
        func_80052d10(0x35, 0xF0, 0x28, 0);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x30000;
        D_800c76b0.unk19A3C |= 0x04000000;
        (*(u8 *)((s8 *)(arg0) + (7))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;

    case 1:
        if ((u8) (*(u8 *)((s8 *)(arg0) + (7))) < 3U) {
            ovl15_80164e5c((s32) (*(u8 *)((s8 *)(arg0) + (7))));
            (*(u8 *)((s8 *)(arg0) + (7))) += 1;
        }
        func_80032ef4(arg0, func_80032d14((s32) (*(s16 *)((s8 *)(temp_s1) + (0x2A))), (s32) (*(s16 *)((s8 *)(temp_s1) + (0x32))), (s32) (*(s16 *)((s8 *)(arg0) + (0x2A))), (s32) (*(s16 *)((s8 *)(arg0) + (0x32)))), 0x80);
        (*(u8 *)((s8 *)(arg0) + (6))) += func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        break;
    }
}
