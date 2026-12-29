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
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x19D40 - 0x19A60];
    s32 *f19D40;
} S_800c76b0;

extern s32 func_80032dbc();
extern f32 func_80077adc();
extern s32 func_80089d54();
extern S_800c76b0 D_800c76b0;
void ovl29_801689d4(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        D_800c76b0.f19A5C |= 0x40;
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 1;
        func_80077adc(0x04000001, (unsigned char *)(arg0) + 0x28);
    case 1:
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        func_80089d54(arg0, arg1, arg2, 0x400);
        func_80032dbc(arg0, (*(s32 *)((s8 *)(D_800c76b0.f19D40) + (0x28))), (*(s32 *)((s8 *)(D_800c76b0.f19D40) + (0x30))), 0x100);
        return;
    }
}
