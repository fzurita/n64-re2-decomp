typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u16 f04;
    u16 f06;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u16 f0C;
    u16 f0E;
    u16 f10;
    u16 f12;
    s32 f14;
    u16 f18;
    u8 pad1A[8];
    s16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u8 pad2A[0xA];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3A;
} Obj3b2dc;

typedef struct {
    u8 pad0[0x19A4C];
    s32 f19A4C;
    s32 f19A50;
    s32 f19A54;
} Global3b2dc;

extern void func_80039738(void);
extern void func_80039b5c(s32, s32, s32);
extern s32 func_800609e0(s32 *, s32, s16 *, s32);
extern s32 func_80069f1c(s32 *, s32, s32, s32);
extern Global3b2dc D_800c76b0;
extern void (*D_800eb9b0[])(void);
extern Obj3b2dc *D_800ebb94;
extern s32 D_8011270c;

void func_8003b2dc(void) {
    s32 sp10[3];
    s16 sp20[4] = { -800, 0, 400, 200 };
    s32 temp_v0;

    {
        Obj3b2dc *p = D_800ebb94;
        if (p->f34 > 32000 || p->f38 > 32000) {
            p->f00 = 0;
            p->f18 = 0;
        }
    }
    {
        Obj3b2dc *p = D_800ebb94;
        if (p->f34 < -32000 || p->f38 < -32000) {
            p->f00 = 0;
            p->f18 = 0;
        }
    }
    sp10[0] = D_800ebb94->f34;
    sp10[1] = D_800ebb94->f36;
    sp10[2] = D_800ebb94->f38;
    func_80039b5c(0xA0, 0x82, 0x3C);
    if (func_800609e0(sp10, D_800ebb94->f22, sp20, 0x30011) != 0) {
        D_800c76b0.f19A4C = D_800ebb94->f34;
        D_800c76b0.f19A50 = D_800ebb94->f36;
        D_800c76b0.f19A54 = D_800ebb94->f38;
        D_800eb9b0[D_800ebb94->f02]();
        return;
    }
    temp_v0 = func_80069f1c(sp10, 2, 0x2000, 0);
    sp10[1] = temp_v0;
    D_800ebb94->f14 = temp_v0 - 10;
    if (func_800609e0(sp10, D_800ebb94->f22, sp20, 0x20011) != 0) {
        D_800eb9b0[D_800ebb94->f02]();
        return;
    }
    if (D_8011270c != 0) {
        Obj3b2dc *p = D_800ebb94;
        p->f0C -= (s8)p->f08;
        p->f0E -= (s8)p->f09;
        p->f10 -= (s8)p->f0A;
        p->f24 -= p->f0C;
        p->f26 -= p->f0E;
        p->f28 -= p->f10;
        p->f0C -= (s8)p->f08;
        p->f0E -= (s8)p->f09;
        p->f10 -= (s8)p->f0A;
        p->f24 -= (s16)p->f0C / 3;
        p->f26 -= (s16)p->f0E / 3;
        p->f28 -= (s16)p->f10 / 3;
        func_80039738();
        D_800eb9b0[D_800ebb94->f03]();
    }
}
