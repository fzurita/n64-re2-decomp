typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s32 w[4];
} Vec16;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0xC];
    u16 f0C;
    u8 pad0E[2];
    u16 f10;
} SubPoly;

typedef struct {
    u8 pad0[8];
    u8 f08[0x50];
    u8 f58[2];
    u16 f5A;
    u8 pad5C[0xC4];
    SubPoly *f120;
    u8 pad124[0x54];
} Part29;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A3C];
        u32 f1A3C;
        u8 pad1A40[0x20];
        u32 f1A60;
    } s18000;
} GameState;

typedef struct {
    u8 pad0[4];
    u8 f04;
    u8 pad05[0x61];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[2];
    u16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    u8 pad1F4[0x24];
    s32 f218;
    u8 pad21C[0x18];
    Part29 *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x44];
    u8 f2B4;
    u8 f2B5;
    u8 f2B6;
    u8 f2B7;
    u16 f2B8;
    s8 f2BA;
    u8 pad2BB[5];
    u16 f2C0;
    u8 pad2C2[8];
    u8 f2CA;
} Work29;

extern u32 func_80033604(void);
extern void func_80033648(void *);
extern void func_800349d0(void *, s32, s16 *);
extern void func_80040e58(void *, void *);
extern void func_8004db5c(void *);
extern void func_8004dcb8(void *, s32);
extern void func_800653d0(void *, Vec16 *, s32, s32);
extern void func_80066288(void *, Part29 *);
extern void ovl29_80167c0c(void *);
extern void ovl29_80168ee8(void *, Part29 *);
extern void ovl29_801691dc(void *, Part29 *);

extern GameState D_800c76b0;
extern s32 D_800e1130;
extern Vec16 D_800e1158;
extern void (*ovl29_D_80169780[])(void *, s32, s32);
extern s8 ovl29_D_801697a0[];
extern s8 ovl29_D_801697ea;
extern s8 ovl29_D_801697eb;

void ovl29_80161cf0(Work29 *arg0) {
    s32 pad[2];
    Vec16 vec;
    s16 lim[2] = { 500, 0 };
    s16 sp30;
    Part29 *p;
    vec = D_800e1158;
    func_800653d0(arg0, &vec, 0, 0);
    if (!(D_800c76b0.s18000.f1A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        if (arg0->f2B8 & 2) {
            arg0->f2B4--;
            if (arg0->f2B4 == 0xFF) {
                if (arg0->f2B5 != 0) {
                    arg0->f2B5--;
                }
                arg0->f2B4 = 15;
                if (arg0->f2B5 == 0) {
                    arg0->f2B8 &= ~2;
                }
            }
        }
        if (arg0->f1F2 < 501) {
            if (arg0->f2C0 != 0) {
                arg0->f2C0--;
            }
        }
        if (!(D_800c76b0.s18000.f1A3C & 0x20)) {
            arg0->f2B7--;
            if (arg0->f2B7 == 0xFF && arg0->f2C0 != 0) {
                arg0->f2B7 = 7;
                if (arg0->f1F2 > 0 && arg0->f1F2 < lim[arg0->f1AA & 1]) {
                    arg0->f1F2++;
                }
            }
        }
        if (arg0->f2B6 != 0) {
            arg0->f2B6--;
        }
        if (arg0->f2CA != 0) {
            arg0->f2CA--;
        }
        if (arg0->f2B8 & 0x20) {
            p = &arg0->f234[1];
            p->f120->f0C = 0x1000 - (ovl29_D_801697a0[arg0->f2BA] * 16);
            func_80066288(arg0, p);
            p = &arg0->f234[2];
            p->f120->f0C -= (1 - ((arg0->f2BA & 1) * 2)) << 7;
            p->f120->f10 += (1 - ((arg0->f2BA & 1) * 2)) << 7;
            func_80066288(arg0, p);
            arg0->f2BA = (arg0->f2BA + 1) & 0x3F;
            if ((arg0->f2BA) & 0x10) {
                ovl29_D_801697ea = 7 - ((func_80033604() & 0xFF) % 15);
                ovl29_D_801697eb = 7 - ((func_80033604() & 0xFF) % 15);
            }
        }
        ovl29_D_80169780[arg0->f04](arg0, arg0->f1A4, arg0->f218);
        ovl29_80167c0c(arg0);
        arg0->f250 = &D_800e1130;
        func_800349d0(arg0, arg0->f66, &sp30);
        sp30 &= 0xFFF;
        if (sp30 >= 0x801) {
            sp30 -= 0xFFF;
        }
        p = &arg0->f234[3];
        p->f5A += sp30;
        func_80040e58(p->f58, p->f08);
        p->f5A -= sp30;
        ovl29_80168ee8(arg0, &arg0->f234[4]);
        ovl29_801691dc(arg0, &arg0->f234[4]);
        func_80033648(arg0);
        func_8004db5c(arg0);
        func_8004dcb8(arg0, 0x400);
    }
}
