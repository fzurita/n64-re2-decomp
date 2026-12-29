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
    u8 pad0[0x19C72];
    s16 unk_19C72;
} GlobalC76B0;

extern s32 func_80032dbc();
extern s32 func_80032f64();
extern s32 func_80036c68();
extern s32 func_8006a42c();
extern s32 ovl22_801621c4();
extern s32 ovl22_80162b88();
extern s32 ovl22_801633bc();
extern GlobalC76B0 D_800c76b0;

void ovl22_801638e0(void *arg0) {
    s32 a1;

    ovl22_801633bc(arg0);
    if (D_800c76b0.unk_19C72 >= 0 && *(u32 *)((s8 *)arg0 + 0x28C) < 0xED8U) {
        *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        return;
    }
    ovl22_801621c4(arg0);
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s16 *)((s8 *)arg0 + 0x1F4) = 0;
        *(s16 *)((s8 *)arg0 + 0x1F6) = 0;
        *(u8 *)((s8 *)arg0 + 6) += 1;
    case 1:
        func_80036c68(arg0, 8, 0xF, 0);
        a1 = *(s32 *)((s8 *)arg0 + 0x1B0);
        if (a1 != 0) {
            u16 dir = func_8006a42c((s8 *)arg0 + 0x28, a1);
            if (func_80032f64(arg0, (s16)((dir * 0x400) + 0x800), 0x50) == 0) {
                *(s16 *)((s8 *)arg0 + 0x1F4) += 1;
            } else if (*(s16 *)((s8 *)arg0 + 0x1F4) < 0x10) {
                *(s16 *)((s8 *)arg0 + 0x1F4) = 0;
            }
        }
        func_80032dbc(arg0, *(s16 *)((s8 *)arg0 + 0x260), *(s16 *)((s8 *)arg0 + 0x262), 0x20);
        if (*(s16 *)((s8 *)arg0 + 0x1F4) >= 0x3D) {
            *(u16 *)((s8 *)arg0 + 0x66) += ovl22_80162b88(arg0) << 5;
            if (*(s16 *)((s8 *)arg0 + 0x1F4) >= 0x31) {
                *(s16 *)((s8 *)arg0 + 0x1F4) = 0;
            }
        }
        break;
    }
}
