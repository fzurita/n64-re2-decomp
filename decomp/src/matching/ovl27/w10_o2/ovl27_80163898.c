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
    u8 pad0[0x19A78];
    u16 unk_19A78;
    u8 pad1[0x19D3C - 0x19A7A];
    void *unk_19D3C;
} GlobalC76B0;

extern s32 func_80033024();
extern s32 func_80033144();
extern s32 func_80059e00();
extern s32 func_80077d18();
extern s32 func_80080e00();
extern s32 ovl27_80163ab8();
extern s32 ovl27_80163b0c();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;

s32 ovl27_80163898(void *arg0, s32 arg1, s16 arg2) {
    void *s0;
    s32 i;
    s32 v1;

    if (arg1 != 0) {
        s0 = D_800c76b0.unk_19D3C;
    } else {
        s0 = &D_800e1130;
    }
    for (i = 1; i < 3; i++) {
        u8 *p = *(u8 **)((s8 *)arg0 + 0x234) + i * 0x178;
        if (*(s16 *)((s8 *)s0 + 0x1F2) >= 0 &&
            func_80033024((s8 *)s0 + 0x28, p + 0x4C, 0x2BC) != 0 &&
            *(u8 *)((s8 *)arg0 + 0x1A2) == *(u8 *)((s8 *)s0 + 0x1A2)) {
            if (*(u8 *)((s8 *)s0 + 0x26F) & 0x80) {
                return -1;
            }
            if (arg1 == 0) {
                v1 = func_80059e00(arg2, 1);
            } else {
                v1 = func_80080e00(arg0, arg2, 1);
            }
            switch (v1) {
            case 1:
                D_800c76b0.unk_19A78 |= 0x20;
            case 0:
                ovl27_80163ab8(s0, func_80033144(arg0, s0) & 0xFF);
                break;
            case 2:
                ovl27_80163b0c(s0);
                break;
            }
            func_80077d18(0, arg0);
            return 1;
        }
    }
    return 0;
}
