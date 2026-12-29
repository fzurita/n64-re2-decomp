typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR6;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x28C];
        void ***f28C;
        u8 pad290[0x17D0];
        u32 f1A60;
    } s18000;
} GameState;

typedef struct {
    u8 pad0[0x8D8];
    u8 f8D8[0x50];
    u8 f928[4];
    u16 f92C;
    u8 pad92E[0x122];
    u8 fA50[0x30];
    u8 fA80[0x14];
    VECTOR fA94;
    u8 fAA0[4];
    u16 fAA4;
} Parts15;

typedef struct {
    u32 f00;
    u8 f04;
    u8 pad05[8];
    u8 f0D;
    u8 pad0E[0x56];
    SVECTOR6 f64;
    u8 pad6A[6];
    void *f70;
    u8 pad74[0x130];
    s32 f1A4;
    u8 pad1A8[0x6C];
    u32 *f214;
    s32 f218;
    u8 pad21C[0x18];
    Parts15 *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[8];
    u8 f25C;
    s8 f25D;
    u8 pad25E[0x11];
    u8 f26F;
    u8 pad270[0x44];
    u16 f2B4;
    u8 pad2B6[6];
    u32 f2BC;
    u8 pad2C0[3];
    s8 f2C3;
    u16 f2C4;
    u16 f2C6;
    u8 f2C8;
    u8 pad2C9;
    u8 f2CA;
    u8 pad2CB[3];
    u8 f2CE;
    u8 f2CF;
    void (*f2D0)(void *);
    u8 f2D4;
} Work15;

typedef struct {
    u8 pad0[4];
    u32 f04_32;
} Work15Hdr;

typedef struct {
    u32 f00;
} OtherWork;

typedef struct {
    u8 pad0[0x2B8];
    OtherWork *enemies[1];
} PlayerArea;

extern void func_80033648(void *);
extern void func_80034280(void *, s16);
extern void func_800347b0(void *, s16);
extern void func_80036c44(void *, u32);
extern void func_80040e58(void *, void *);
extern void func_8004d3a0(void *, void *);
extern void func_8004da40(void *, VECTOR *);
extern void ovl15_80162e00(void *);
extern void ovl15_80163138(void *);
extern void ovl15_80163210(void *);
extern void ovl15_80163764(void *);
extern GameState D_800c76b0;
extern PlayerArea D_800e1130;
extern s32 D_800e9028;
extern void (*ovl15_D_801660b0[])(void *, s32, s32);

void ovl15_80161cf0(Work15 *arg0) {
    VECTOR pos;
    SVECTOR6 rot;
    Parts15 *parts = arg0->f234;
    OtherWork **p;

    if (!(D_800c76b0.s18000.f1A60 & 0x20000000)) {
        arg0->f25D = 5;
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        ovl15_D_801660b0[arg0->f04](arg0, arg0->f1A4, arg0->f218);
        func_80036c44(arg0, arg0->f2BC);
        arg0->f250 = &D_800e1130;
        arg0->f2BC = ((Work15Hdr *)arg0)->f04_32;
        pos.vx = parts->fA94.vx;
        pos.vy = parts->fA94.vy;
        pos.vz = parts->fA94.vz;
        arg0->f70 = parts->fA80;
        arg0->f00 |= 0x02000000;
        rot.vx = arg0->f64.vx;
        rot.vy = arg0->f64.vy;
        rot.vz = arg0->f64.vz;
        arg0->f64.vx = 0;
        arg0->f64.vy = 0;
        arg0->f64.vz = 0;
        func_8004da40(arg0, &pos);
        arg0->f64.vx = rot.vx;
        arg0->f64.vy = rot.vy;
        arg0->f64.vz = rot.vz;
        arg0->f00 &= ~0x02000000;
        arg0->f70 = &D_800e9028;
        arg0->f0D = 0xFF;
        for (p = D_800e1130.enemies; p != (OtherWork **)D_800c76b0.s18000.f28C; p++) {
            if ((OtherWork *)arg0 != *p && ((*p)->f00 & 1)) {
                func_8004d3a0(*p, arg0);
            }
        }
        ovl15_80163210(arg0);
        ovl15_80162e00(arg0);
        if (arg0->f2B4 & 4) {
            if (arg0->f25C & 4) {
                func_80034280(arg0, arg0->f64.vy);
            } else {
                func_800347b0(arg0, arg0->f64.vy);
            }
        }
        parts->f92C += arg0->f2C6;
        func_80040e58(parts->f928, parts->f8D8);
        parts->f92C -= arg0->f2C6;
        parts->fAA4 += arg0->f2C4;
        func_80040e58(parts->fAA0, parts->fA50);
        parts->fAA4 -= arg0->f2C4;
        if (!(arg0->f2B4 & 2)) {
            ovl15_80163138(arg0);
        }
        if ((*arg0->f214 & 0xF8000000) == 0x28000000) {
            arg0->f2C3 = 1;
        }
        ovl15_80163764(arg0);
        if ((*arg0->f214 & 0xF8000000) == 0x48000000) {
            arg0->f2CE = 0x37;
        }
        func_80033648(arg0);
        if (arg0->f2CE != 0) {
            arg0->f2CE--;
        }
        if (arg0->f2C8 != 0) {
            arg0->f2C8--;
        }
        if (arg0->f2D0 != 0) {
            arg0->f2D0(arg0);
        }
        if (arg0->f2CF != 0) {
            arg0->f2CF--;
        }
        if (arg0->f2CA != 0) {
            arg0->f2CA--;
        }
        if (arg0->f2D4 != 0) {
            arg0->f2D4--;
        }
        arg0->f25D = 6;
    }
}
