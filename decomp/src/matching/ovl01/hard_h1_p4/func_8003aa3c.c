typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 b[8];
} U8x8;

typedef struct {
    u8 pad_0[2];
    u8 f_0x2;
    u8 f_0x3;
    u8 pad_4[4];
    u8 f_0x8;
    u8 f_0x9;
    u8 f_0xA;
    u8 f_0xB;
    s16 f_0xC;
    s16 f_0xE;
    s16 f_0x10;
    u8 pad_12[2];
    s32 f_0x14;
    u16 f_0x18;
    u8 pad_1A;
    s8 f_0x1B;
    u8 pad_1C[6];
    s16 f_0x22;
    s16 f_0x24;
    s16 f_0x26;
    s16 f_0x28;
    u8 pad_2A[0xA];
    s16 f_0x34;
    s16 f_0x36;
    s16 f_0x38;
} Obj3AA3C;

typedef struct {
    u8 pad_0[0x19A4C];
    s32 f_0x19A4C;
    s32 f_0x19A50;
    s32 f_0x19A54;
} SysC76B0;

extern void func_80038a20(u32, s32, void *, void *);
extern void func_80039738(void);
extern void func_80039b5c(u8, u8, u8);
extern s32 func_800609e0(s32 *, s32, void *, s32);
extern s32 func_80069f1c(s32 *, s32, s32, s32);
extern s32 func_80074d64(s32, s32);
extern const U8x8 D_800b8738;
extern SysC76B0 D_800c76b0;
extern s32 D_800e9028;
extern void (*D_800eb9b0[])(s8);
extern Obj3AA3C *D_800ebb94;
extern s32 D_8011270c;

void func_8003aa3c(void) {
    s32 sp10[3];
    U8x8 sp20 = D_800b8738;
    s32 h;
    s32 hit;

    h = func_80074d64(D_800ebb94->f_0x34, D_800ebb94->f_0x38);
    if (h != 0) {
        do { if (h < D_800ebb94->f_0x36) goto hit_top; } while (0);
    }
    goto do_else;
hit_top:
    {
        D_800ebb94->f_0x36 += 500;
        func_80038a20(0x1A051C00, D_800ebb94->f_0x22, &D_800e9028, &D_800ebb94->f_0x34);
        D_800eb9b0[D_800ebb94->f_0x2 + D_800ebb94->f_0x1B](D_800ebb94->f_0x1B);
    } return;
do_else:
    {
    D_800ebb94->f_0xB--;
    sp10[0] = D_800ebb94->f_0x34;
    sp10[1] = D_800ebb94->f_0x36;
    sp10[2] = D_800ebb94->f_0x38;
    func_80039b5c(0xA0, 0x82, 0x3C);
    D_800ebb94->f_0x14 = func_80069f1c(sp10, 2, 0x2000, 0) - 10;
    sp10[1] += 1000;
    hit = func_800609e0(sp10, D_800ebb94->f_0x22, &sp20, D_800ebb94->f_0x1B + 0x30009);
    sp10[1] -= 2000;
    hit += func_800609e0(sp10, D_800ebb94->f_0x22, &sp20, D_800ebb94->f_0x1B + 0x30009);
    if (hit != 0 || D_800ebb94->f_0xB == 0) {
        D_800ebb94->f_0x18 |= 0x80;
        D_800c76b0.f_0x19A4C = D_800ebb94->f_0x34;
        D_800c76b0.f_0x19A50 = D_800ebb94->f_0x36;
        D_800c76b0.f_0x19A54 = D_800ebb94->f_0x38;
        D_800eb9b0[D_800ebb94->f_0x2 + D_800ebb94->f_0x1B](D_800ebb94->f_0x1B);
    } else if (D_8011270c != 0) {
        D_800ebb94->f_0xC -= (s8)D_800ebb94->f_0x8;
        D_800ebb94->f_0xE -= (s8)D_800ebb94->f_0x9;
        D_800ebb94->f_0x10 -= (s8)D_800ebb94->f_0xA;
        D_800ebb94->f_0x24 -= D_800ebb94->f_0xC;
        D_800ebb94->f_0x26 -= D_800ebb94->f_0xE;
        D_800ebb94->f_0x28 -= D_800ebb94->f_0x10;
        D_800ebb94->f_0xC -= (s8)D_800ebb94->f_0x8;
        D_800ebb94->f_0xE -= (s8)D_800ebb94->f_0x9;
        D_800ebb94->f_0x10 -= (s8)D_800ebb94->f_0xA;
        D_800ebb94->f_0x24 -= D_800ebb94->f_0xC / 3;
        D_800ebb94->f_0x26 -= D_800ebb94->f_0xE / 3;
        D_800ebb94->f_0x28 -= D_800ebb94->f_0x10 / 3;
        func_80039738();
        D_800eb9b0[D_800ebb94->f_0x3 + D_800ebb94->f_0x1B](D_800ebb94->f_0x1B);
    }
    }
}
