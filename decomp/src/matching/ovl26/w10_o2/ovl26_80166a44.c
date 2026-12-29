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

typedef struct {
    u8 pad0[0xB];
    u8 unk_B;
    u8 padC;
    u8 unk_D;
    u8 padE;
    u8 unk_F;
    u8 pad10[0x11];
    u8 unk_21[4];
} Sub2B4;

extern s16 func_80032e74();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;

s32 ovl26_80166a44(void *arg0) {
    Sub2B4 *s2;
    void *s0;
    s32 s3;
    s16 s1;
    s32 a0;

    s2 = (Sub2B4 *)((s8 *)arg0 + 0x2B4);
    if (*(u8 *)((s8 *)arg0 + 0x2B4) != 0) {
        s0 = D_800c76b0.unk_19D3C;
    } else {
        s0 = &D_800e1130;
    }
    if (*(u8 *)((s8 *)arg0 + 0x2B4) != 0) {
        s3 = *(s32 *)((s8 *)arg0 + 0x290) & 0x3FFFFFFF;
    } else {
        s3 = *(s32 *)((s8 *)arg0 + 0x28C);
    }
    s1 = func_80032e74(arg0, *(s32 *)((s8 *)s0 + 0x28), *(s32 *)((s8 *)s0 + 0x30), 0x100);
    func_80032e74(arg0, *(s32 *)((s8 *)s0 + 0x28), *(s32 *)((s8 *)s0 + 0x30), 0x700);
    if (*(s16 *)((s8 *)s0 + 0x1F2) < 0) {
        return 0;
    }
    if (s3 >= 0x5DD) {
        s2->unk_B = 0x5A;
        return 0;
    }
    if (s2->unk_B != 0) {
        s2->unk_B -= 1;
        return 0;
    }
    a0 = (s1 < 0) ? 1 : 2;
    if (*(u8 *)((u32)a0 + (u32)s2 + 0x21) == 0 && !(D_800c76b0.unk_19A78 & 0x80)) {
        s2->unk_F = a0;
        s2->unk_D = 4;
        *(u8 *)((u32)s2->unk_F + (u32)s2 + 0x21) = 0xF;
        return 1;
    }
    return 0;
}
