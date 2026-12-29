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
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S_slot4;

typedef struct {
    u8 pad0[2];
    u16 f2;
    u8 pad4[0x1C];
} S_cam;

typedef struct {
    u8 pad0[0x24];
    S_cam *f24;
    u8 pad28[4];
    s32 f2C;
} S_rdt;

typedef struct {
    u8 pad0[0x1827C];
    S_rdt *f1827C;
    u8 pad18280[0x17DC];
    u32 f19A5C;
    u8 pad19A60[0x1CA];
    union {
        u16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } f19C2A;
    u8 pad19C2C[0x44];
    u16 f19C70;
    u8 pad19C72[0x795A];
    s16 f215CC;
    u8 pad215CE[0x2E];
    s16 f215FC;
    u8 pad215FE[0x21A];
    S_slot4 f21818[16];
} S_800c76b0;

typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9;
    u8 fA;
    u8 fB;
    u8 padC[4];
    u8 f10;
    u8 pad11[0x357A];
    s8 f358B;
    u8 f358C;
    u8 f358D;
} S_8012bf98;

extern void func_80026910(s32);
extern void func_80026980(s32);
extern void func_80026a88(void);
extern void func_800274e4(s32, s32);
extern void func_800428e0(s32);
extern void func_8004a0a0(void *);
extern void func_8004cdd4(void);
extern void func_8004cec4(s32);
extern void func_8005a3d0(void *);
extern void func_8005aaf8(void *);
extern void func_8006c070(s32);
extern void func_800761ac(u8);
extern void func_8008c054(void *);
extern void func_8008ccbc(s32);
extern S_800c76b0 D_800c76b0;
extern s32 D_800e1130;
extern s32 D_800e911c;
extern s32 D_800e9120;
extern u8 D_800e9182;
extern u8 D_800e9183;
extern s32 D_800e924c;
extern u32 D_8010bfa8;
extern S_8012bf98 D_8012bf98;
extern u8 D_8012f528;
extern s32 D_8012f52c;
extern s32 D_8013a370;

void func_8008bb10(void) {
    S_8012bf98 *m;

    func_8006c070(0);
    m = &D_8012bf98;
    func_8008ccbc(1);
    if (D_800c76b0.f215CC == 0x32 || D_800c76b0.f215CC == 0x4B || D_800c76b0.f215CC == 0x43) {
        u8 t0 = m->f8;
        u8 t1 = m->fA;
        D_8012bf98.f8 = 0x80;
        D_8012bf98.fA = 0;
        m->f358B = 1;
        m->f358C = t0;
        m->f358D = t1;
    }
    if (m->f10 == 1) {
        func_8008c054(&D_800e1130);
        func_8005aaf8(&D_800e1130);
        func_8005a3d0(&D_800e1130);
    }
    if (m->fB != m->fA) {
        D_800c76b0.f19C2A.h &= 0xF000;
        if (m->fA != 0) {
            D_800c76b0.f19C2A.h |= D_800c76b0.f21818[m->f8].f0;
        } else {
            D_800c76b0.f19C2A.h &= 0xF000;
        }
        func_8005aaf8(&D_800e1130);
        func_8005a3d0(&D_800e1130);
        if (D_800c76b0.f19A5C & 0x10000) {
            func_8004a0a0(&D_800e1130);
        }
        func_800761ac(D_800c76b0.f19C2A.b.lo);
    }
    if (m->f10 == 2) {
        D_800e9183 = 1;
    } else {
        D_800e9183 = 2;
    }
    m->f10 = 0;
    if (D_800c76b0.f21818[m->f8].f1 != 0) {
        D_800c76b0.f19C70 |= 1;
    }
    D_800e9182 = 2;
    func_80026980(D_8013a370);
    func_800274e4(0, 0);
    {
        s32 cam = D_8012f528;
        D_800c76b0.f215FC = cam;
        func_800428e0(D_800c76b0.f1827C->f24[cam].f2 >> 7);
    }
    D_800c76b0.f1827C->f2C = D_8012f52c;
    func_8004cec4(0);
    D_800e9120 = -1;
    D_800e911c = -1;
    D_8010bfa8 >>= 1;
    func_80026910(D_800e924c);
    func_80026a88();
    func_8004cdd4();
}
