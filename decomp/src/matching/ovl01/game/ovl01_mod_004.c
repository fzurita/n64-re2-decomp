/* Merged Pure-C TU: ovl01/game/ovl01_mod_004 (8 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s32 f00;
    s32 f04;
    void *f08;
    s32 f0c;
    void *f10;
    s32 f14;
    void *f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    void *f30;
    s32 f34;
    s32 f38;
    s32 f3c;
} S2584c;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0a;
    s16 f0c;
    s16 f0e;
    s32 f10;
} S25a60;
typedef struct {
    u8 pad[0x21270];
    s16 f21270;
} G800c76b0;
typedef struct {
    s32 v[10];
} Elem25b1c;
typedef struct Entry28 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} Entry28;

extern u8 D_80018a80[];
extern u8 D_80018b50[];
extern s32 D_8001b740;
extern s32 D_800bb680;
extern s32 D_800c4ea0;
extern s32 D_800c56e4;
extern s32 D_800c69b8;
extern S2584c *D_800c763c;
extern s32 D_800e910c;
extern s32 D_800c56e8;
extern s32 D_8010b6e8;
extern s16 *D_8010b6e0;
extern s16 *D_8010b6e4;
extern s32 D_8010b6d0;
extern s32 D_800c52d8;
extern s32 D_800c52dc;
extern u16 D_800c4eb6;
extern S25a60 D_800c4eb8;
extern S25a60 D_800c4f08;
extern G800c76b0 D_800c76b0;
extern s32 D_8010b6f8;
extern s32 D_800c7640;
extern s32 D_800c4f70;
extern s32 D_800c4f74;
extern u32 D_801137dc;
extern s32 D_800c4f60;
extern s32 D_800c4eb4;
extern s32 D_800c56e0;
extern s32 D_800c764c;
extern s32 D_800c7650;
extern s32 D_800c7654;
extern s32 D_800c7658;
extern s32 D_800c765c;
extern s32 D_800c7660;
extern s32 D_800c7664;
extern s32 D_800c7668;
extern s32 D_800c766c;
extern s32 D_800c7670;
extern s32 D_801314cc;
extern s32 D_801344c0;
extern s32 D_800e924c;

extern void func_80004954(void);
extern void func_8006be10(void);
extern void func_8000e350(s32);
extern void func_8008af50(s32);
extern s32 func_8008b0ec(s32);
extern void func_80025474(s32);
extern void func_800254f4(s32);
extern void func_80025574(s32);
extern void func_800850e0(void);
extern s32 func_8008b048(s32);
extern s32 func_8004cfcc(s32);
extern s32 func_8008af80(s32);
extern void func_8000e210(S25a60 *);
extern void func_8006cdf0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_80042a90(void);
extern s32 func_80026910();
extern s32 func_80026a88();
void func_80025ba8(s32 arg0);

void func_8002584c(S2584c *arg0) {
    u8 *p = D_80018a80;
    D_800c763c = arg0;
    arg0->f00 = 1;
    arg0->f0c = D_80018b50 - p;
    arg0->f14 = 0x1000;
    arg0->f1c = 0x800;
    arg0->f10 = &D_8001b740;
    arg0->f08 = p;
    arg0->f18 = &D_800bb680;
    arg0->f28 = D_800c4ea0;
    arg0->f2c = D_800c56e4;
    arg0->f20 = 0;
    arg0->f24 = 0;
    arg0->f30 = &D_800c69b8;
    arg0->f38 = 0;
    arg0->f3c = 0;
}

void func_800258d8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void func_80026980(s32);
    extern s32 D_801137f0;
    extern s32 D_801137f4;

    s32 i;
    s16 *p;
    s32 tmp;

    func_80004954();
    func_80026980(0xC);
    D_800e910c = -1;
    D_800c56e8 = D_8010b6e8;
    func_80025ba8(0xC);
    func_8006be10();
    func_8000e350(1);

    i = D_801137f0 * D_801137f4 * 2;
    if (D_8010b6e0 > D_8010b6e4) p = D_8010b6e4; else p = D_8010b6e0;
    while (--i != -1) {
        *p++ = 0;
    }

    func_8008af50(3);
    tmp = func_8008b0ec(0x3A98);
    D_800c4ea0 = tmp;
    D_800c56e4 = tmp + 0x3A98;
    func_8008af50(1);
    func_80025474(arg0);
    func_800254f4(arg1);
    func_80025574(arg2);
    func_8002584c(arg3);
    func_800850e0();
    D_8010b6d0 = func_8004cfcc(func_8008b048(1));
    func_8008af50(3);
    D_800c52d8 = func_8008af80(0xAF800);
    D_800c52dc = func_8008af80(0x5C000);
    func_8008af50(1);
}

void func_80025a60(void) {
    extern s32 D_801137d8;

    s16 v;

    D_800c4eb8.f02 = 0x800;
    D_800c4eb8.f06 = 0x800;
    D_800c4f08.f02 = 0x800;
    D_800c4f08.f06 = 0x800;
    D_800c4f08.f10 = D_8010b6f8;
    D_800c4eb8.f10 = D_800c56e8 - (D_800c76b0.f21270 * (D_801137d8 << 1));
    v = D_800c4eb6 << 2;
    D_800c4eb8.f0a = v;
    D_800c4eb8.f0e = v;
    D_800c4f08.f0a = v;
    D_800c4f08.f0e = v;
    func_8000e210(&D_800c4eb8);
    func_8000e210(&D_800c4f08);
}

s32 func_80025b0c(void) {
    return D_800c7640;
}

void func_80025b1c(s32 arg0) {
    extern Elem25b1c D_800c4f80[];

    func_8006cdf0(
        D_800c4f80[arg0].v[0],
        D_800c4f80[arg0].v[1],
        D_800c4f80[arg0].v[2],
        D_800c4f80[arg0].v[3],
        D_800c4f80[arg0].v[4],
        D_800c4f80[arg0].v[5],
        D_800c4f80[arg0].v[6],
        D_800c4f80[arg0].v[7],
        D_800c4f80[arg0].v[8],
        D_800c4f80[arg0].v[9],
        D_800c4f70,
        D_800c4f74
    );
}

void func_80025ba8(s32 arg0) {
    extern Entry28 D_800c4f80[];
    extern u32 D_801137f0;
    extern u32 D_801137f4;
    extern u32 D_801137d8;

    u32 area;
    Entry28 *p;

    area = D_801137f0 * D_801137f4;
    while (area < (u32)((D_800c4f80[arg0].f0 - D_800c4f80[arg0].fC - D_800c4f80[arg0].f8) *
                        (D_800c4f80[arg0].f4 - D_800c4f80[arg0].f14 - D_800c4f80[arg0].f10))) {
        arg0--;
    }
    D_800c7640 = arg0;
    func_80025b1c(arg0);
    func_80042a90();
    D_800c4f60 = 1;
    D_800c4eb4 = ((D_801137d8 * D_801137dc) + 0x1FF) >> 9;
    func_80025a60();
    D_800c56e0 = D_800c7640;
    D_800c764c = D_800c4f80[D_800c7640].f0;
    D_800c7650 = D_800c4f80[D_800c7640].f4;
    D_800c7654 = D_800c4f80[D_800c7640].f8;
    D_800c7658 = D_800c4f80[D_800c7640].fC;
    D_800c765c = D_800c4f80[D_800c7640].f10;
    D_800c7660 = D_800c4f80[D_800c7640].f14;
    D_800c7664 = D_800c4f80[D_800c7640].f18;
    D_800c7668 = D_800c4f80[D_800c7640].f1C;
    D_800c766c = D_800c4f80[D_800c7640].f20;
    D_800c7670 = D_800c4f80[D_800c7640].f24;
}

void func_80025d60(void) {
    if (D_801314cc != 0) {
        D_801344c0 = 1;
    }
}

void func_80025d80(void) {
    extern s32 func_80026980();

    func_80026980(D_800c56e0);
    func_80026910(D_800e924c);
    func_80026a88();
}
