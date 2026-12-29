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
    u8 f00;
    s8 f01;
    s8 f02;
    u8 f03;
    s8 f04;
    u8 pad05[3];
    s8 f08;
    u8 pad09[0x174 - 9];
} ScriptCtx;

typedef struct {
    ScriptCtx ctx[14];
    u8 pad1458[8];
    s32 f1460;
    u8 pad1464[2];
    u8 f1466;
    u8 f1467;
    u8 f1468;
    s8 f1469;
    s8 f146A;
    s8 f146B;
    s8 f146C;
    s8 f146D;
    u8 f146E;
} Global113AD0;

typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad19A60[0x18];
    s16 f19A78;
    s16 f19A7A;
    u8 pad19A7C[4];
    s32 f19A80;
    u8 pad19A84[0x1A6];
    u16 f19C2A;
    u8 pad19C2C[0x114];
    s32 f19D40;
    u8 pad19D44[0x78C6];
    s16 f2160A;
    s16 f2160C;
    u8 pad2160E[0x42];
    s32 f21650;
} GlobalC76B0;

extern void func_8006d5a8(void);
extern u8 D_80012888;
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e8db4[64];
extern Global113AD0 D_80113ad0;

void func_8006d458(void) {
    GlobalC76B0 *g = &D_800c76b0;
    u32 i;
    s32 *p;
    ScriptCtx *q;

    q = D_80113ad0.ctx;
    i = 0;
    do {
        q->f03 = i;
        q->f01 = 0;
        q->f02 = 0;
        q->f04 = -1;
        q->f08 = -1;
        q++;
        i++;
    } while (i < 10U);
    func_8006d5a8();
    g->f21650 = 0;
    D_80113ad0.f1469 = 0;
    D_80113ad0.f146A = 0;
    D_80113ad0.f146B = 0;
    D_80012888 = 0x78;
    D_800c76b0.f19A5C &= ~0x800;
    D_800c76b0.f19A5C &= ~0x400;
    g->f19A78 = 0;
    g->f19A7A = 0;
    g->f2160A = -1;
    g->f2160C = -1;
    D_80113ad0.f1466 = 0xFF;
    D_80113ad0.f1467 = 0xFF;
    D_80113ad0.f1468 = 0xFF;
    D_80113ad0.f146C = 0;
    D_80113ad0.f146D = 0;
    D_80113ad0.f146E = 0xFF;
    D_80113ad0.f1460 = D_800c76b0.f19D40;
    p = D_800e8db4;
    i = 0x40;
    do {
        *p = -1;
        i--;
        p++;
    } while (i != 0);
    if (D_800c76b0.f19A80 & 0x400) {
        D_800c76b0.f19A80 &= ~0x400;
    }
    D_800c76b0.f19C2A &= 0xFFF;
}
