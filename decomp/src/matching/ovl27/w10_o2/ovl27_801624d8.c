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
    u8 pad0[0x19D3C];
    void *unk_19D3C;
} GlobalC76B0;

extern s32 func_80032d14();
extern s32 func_80033604(void);
extern s32 func_80089d54();
extern s32 ovl27_8016375c();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;

void ovl27_801624d8(void *arg0, s32 arg1, s32 arg2) {
    void *v0;
    s32 s0;
    void *s2;
    u8 *s3;

    s2 = *(void **)((s8 *)arg0 + 0x250);
    s3 = (u8 *)s2 + 0x2B4;
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 4:
        break;
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        s0 = func_80033604();
        *(s32 *)((s8 *)arg0 + 0x1E8) = (((s0 & 1) + 5) << 0x18) + ((func_80033604() & 7) << 0x10) + 0x700;
        if (*s3 != 0) {
            v0 = D_800c76b0.unk_19D3C;
        } else {
            v0 = &D_800e1130;
        }
        *(s16 *)((s8 *)arg0 + 0x1F4) = func_80032d14(
            *(s16 *)((s8 *)arg0 + 0x2A),
            *(s16 *)((s8 *)arg0 + 0x32),
            *(s16 *)((s8 *)v0 + 0x2A),
            *(s16 *)((s8 *)v0 + 0x32));
    case 1:
        *(s16 *)((s8 *)arg0 + 0x2BC) = *(u16 *)((s8 *)arg0 + 0x1F4) - *(u16 *)((s8 *)s2 + 0x66);
        *(s16 *)((s8 *)arg0 + 0x2C2) -= (func_80033604() & 0x1F) | 0x100;
        if (*(s16 *)((s8 *)arg0 + 0x2C2) < -0x3FF) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
        }
        break;
    case 2:
        if (s3[0xF] != 0) {
            *(u8 *)((s8 *)arg0 + 6) = 3;
            *(s32 *)((s8 *)arg0 + 0x1E8) = (*(u8 *)((s8 *)arg0 + 0x2B4) << 0x13) + 0x01000700;
        }
        break;
    case 3:
        *(s16 *)((s8 *)arg0 + 0x2BC) = *(u16 *)((s8 *)arg0 + 0x1F4) - *(u16 *)((s8 *)s2 + 0x66);
        *(s16 *)((s8 *)arg0 + 0x2C2) += (func_80033604() & 0x1F) | 0x100;
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (*(s16 *)((s8 *)arg0 + 0x2C2) >= 0) {
            *(u8 *)((s8 *)arg0 + 6) = 4;
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x200);
    ovl27_8016375c(arg0, 0);
}
