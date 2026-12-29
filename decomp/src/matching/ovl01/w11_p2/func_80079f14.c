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
    u32 f00;
    u8 pad04[0xA4];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    u8 padB8[0xC];
    u16 fC4;
    u16 fC6;
    s32 fC8;
    s32 fCC;
} PartCopy;

typedef struct {
    u32 f00;
    u8 pad04[0x18];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x30];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[6];
    void *f64;
    u8 pad68[0x12C - 0x68];
    void *f12C;
    s16 f130;
    s16 f132;
} Sub1780;

typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0x1028 - 0x38];
    PartCopy f1028;
    u8 pad10F8[0x1608 - 0x10F8];
    PartCopy f1608;
    u8 pad16D8[0x1780 - 0x16D8];
    Sub1780 f1780;
} Sub234;

typedef struct {
    u8 pad0[4];
    u8 f04;
    u8 f05;
    u8 pad06[0x1AA - 6];
    u16 f1AA;
    u8 pad1AC[0x1ED - 0x1AC];
    u8 f1ED;
    u8 pad1EE[4];
    u16 f1F2;
    u8 pad1F4[0xA];
    s16 f1FE;
    u8 pad200[0x34];
    Sub234 *f234;
    u8 pad238[0x1C];
    void *f254;
    u8 pad258[4];
    u8 f25C;
    u8 pad25D[0x2A0 - 0x25D];
    void (*f2A0)(void);
    void (*f2A4)(void);
    u8 pad2A8[0x10];
    s16 f2B8;
    s16 pad2BA;
    s16 f2BC;
    u8 pad2BE;
    u8 f2BF;
    s16 f2C0;
    u8 pad2C2[4];
    u8 f2C6;
} Obj79f14;

typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad18288[0x19A5C - 0x18288];
    u32 f19A5C;
    u8 pad19A60[0x21960 - 0x19A60];
    u16 f21960;
} GlobalC76B0;

extern s32 func_80035c08(Obj79f14 *, s32);
extern void func_800805d8(void);
extern void func_800805f4(void);
extern s32 func_800837ac(void *, s32);
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;
extern s32 D_800e8cc0;

void func_80079f14(Obj79f14 *arg0) {
    u8 *s;
    u8 *p;

    if (arg0->f1AA & 0x400) {
        arg0->f1AA |= 0x800;
    }
    arg0->f234->f1608.f00 = 0;
    if (arg0->f1AA & 0x800) {
        Sub234 *v = arg0->f234;
        arg0->f1AA &= ~0x800;
        s = (u8 *)&v->f1608;
        p = (u8 *)&v->f1028;
        ((PartCopy *)p)->fA8 = ((PartCopy *)s)->fA8;
        ((PartCopy *)p)->fAC = ((PartCopy *)s)->fAC;
        ((PartCopy *)p)->fB0 = ((PartCopy *)s)->fB0;
        ((PartCopy *)p)->fB4 = ((PartCopy *)s)->fB4;
        ((PartCopy *)p)->fC4 = ((PartCopy *)s)->fC4;
        ((PartCopy *)p)->fC6 = ((PartCopy *)s)->fC6;
        ((PartCopy *)p)->fCC = ((PartCopy *)s)->fCC;
        ((PartCopy *)p)->fC8 = ((PartCopy *)s)->fC8;
        v->f1028.f00 = 1;
        v->f1608.f00 = 0;
    }
    p = (u8 *)&arg0->f234->f1780;
    s = (u8 *)arg0->f234;
    ((Sub234 *)s)->f1780.f00 = 0;
    ((Sub1780 *)p)->f64 = ((Sub234 *)s)->f38;
    ((Sub1780 *)p)->f1C = 0x42;
    ((Sub1780 *)p)->f12C = s;
    ((Sub1780 *)p)->f20 = -0x28E;
    ((Sub1780 *)p)->f24 = 0;
    ((Sub1780 *)p)->f58 = 0;
    ((Sub1780 *)p)->f5A = 0;
    ((Sub1780 *)p)->f5C = 0;
    ((Sub1780 *)p)->f130 = 0;
    ((Sub1780 *)p)->f132 = 0;
    if (func_800837ac(&D_800e8cc0, 0x50) != 0) {
        ((Sub234 *)s)->f1780.f00 = 1;
    }
    arg0->f234->f00 |= 0x4000;
    arg0->f2A0 = func_800805d8;
    arg0->f2A4 = func_800805f4;
    if (!(arg0->f1AA & 0x80)) {
        D_800c76b0.f18284 = func_80035c08(arg0, D_800c76b0.f18284);
    }
    arg0->f1AA |= 0x80;
    if (D_800c76b0.f19A5C & 0x10000000) {
        arg0->f254 = &D_800e1130;
        arg0->f04 = 1;
        arg0->f25C = 0;
        arg0->f05 = 0;
        arg0->f1F2 = D_800c76b0.f21960;
        arg0->f1FE = 200;
    }
    arg0->f2B8 = 0;
    arg0->f2C0 = 0;
    arg0->f2BC = 0;
    arg0->f2BF = 0;
    arg0->f2C6 = 0;
    arg0->f1ED = 0;
}
