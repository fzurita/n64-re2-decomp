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

extern void func_80040e58(void *, void *);
extern s32 func_800837ac(void *, s32);

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x7F00];
    u16 f21960;
} S_800c76b0;

typedef struct {
    u32 f0;
    u8 pad4[4];
    u8 f8[0x14];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x30];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u16 pad5E;
    u8 pad60[4];
    void *f64;
    u8 pad68[0xC4];
    void *f12C;
    s16 f130;
    s16 f132;
} Sub1608;

typedef struct {
    u8 pad0[0x38];
    u8 f38[0x15D0];
    Sub1608 f1608;
} Sub_7a250;

typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 pad6[0x1E7];
    u8 f1ED;
    u8 pad1EE[4];
    u16 f1F2;
    u8 pad1F4[0xA];
    s16 f1FE;
    u8 pad200[0x34];
    Sub_7a250 *f234;
    u8 pad238[0x1C];
    void *f254;
    u8 pad258[4];
    u8 f25C;
    u8 pad25D[0x5B];
    s16 f2B8;
    u16 pad2BA;
    s16 f2BC;
    u8 pad2BE;
    u8 f2BF;
    s16 f2C0;
    u8 pad2C2[4];
    u8 f2C6;
} Arg_7a250;

extern S_800c76b0 D_800c76b0;
extern s32 D_800e1130;
extern s32 D_800e8ce0;

void func_8007a250(Arg_7a250 *arg0) {
    Sub_7a250 *s1;
    Sub1608 *s0;

    if (D_800c76b0.f19A5C & 0x10000000) {
        u16 hp;
        arg0->f254 = &D_800e1130;
        arg0->f4 = 1;
        arg0->f25C = 0;
        arg0->f5 = 0;
        hp = D_800c76b0.f21960;
        arg0->f1FE = 0xC8;
        arg0->f1F2 = hp;
    }
    s1 = arg0->f234;
    arg0->f2B8 = 0;
    arg0->f2C0 = 0;
    arg0->f2BC = 0;
    arg0->f2BF = 0;
    arg0->f2C6 = 0;
    arg0->f1ED = 0;
    s0 = &s1->f1608;
    s1->f1608.f0 = 0;
    s0->f64 = s1->f38;
    s0->f1C = 8;
    s0->f12C = s1;
    s0->f20 = -0x1AD;
    s0->f24 = 0;
    s0->f58 = 0;
    s0->f5A = 0;
    s0->f5C = 0;
    func_80040e58(&s1->f1608.f58, s1->f1608.f8);
    s0->f130 = 0;
    s0->f132 = 0;
    s1->f1608.f0 |= 0x40;
    if (func_800837ac(&D_800e8ce0, 0xFF) != 0) {
        s1->f1608.f0 |= 1;
    }
}
