#include "common.h"

typedef struct {
    u8 b[8];
} Arr8;

typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x44];
    s32 f4C;
    u8 pad50[0xE0];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
} Part11;

typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 pad09[0x123];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x64];
    u8 f1A0;
    u8 f1A1;
    u8 pad1A2[8];
    u16 f1AA;
    u8 pad1AC[0x3C];
    u32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
    s16 f1F2;
    u8 pad1F4[0x14];
    void *f208;
    u8 pad20C[0x20];
    s32 f22C;
    s32 f230;
    Part11 *f234;
    u8 pad238[0x24];
    s8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A;
    u8 f26B;
    s16 f26C;
    u8 pad26E;
    u8 f26F;
    u8 pad270[0xA];
    s16 f27A;
    u8 pad27C[8];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x28];
    u8 f2B4;
    s8 f2B5;
    u16 f2B6;
    u8 pad2B8[6];
    s8 f2BE;
    s8 f2BF;
    u8 pad2C0[0xC];
    s8 f2CC;
    s8 f2CD;
    u8 pad2CE[4];
    s16 f2D2;
    u8 pad2D4;
    s8 f2D5;
    s8 f2D6;
    s8 f2D7;
    s8 f2D8;
} Work11;

typedef struct {
    u8 pad0[0x18298];
    void *f18298[0x40];
    void *f18398[0x40];
    u8 pad18498[0x15A4];
    u32 f19A3C;
    u8 pad19A40[0x36];
    u8 f19A76;
} GameState;

extern s32 func_80033604(void);
extern void func_800339dc(void **, s32, s32, s32, void *);
extern void func_800341ec(void *, s32, s32, s32);
extern void func_8008794c(Work11 *, Part11 *, s32);
extern void func_80089d54(Work11 *, s32, s32, s32);
extern void ovl11_80167910(Work11 *);
extern void ovl11_8016c0b4(void);
extern void ovl11_8016caf8(void);

extern GameState D_800c76b0;
extern Arr8 ovl11_D_8016dcfc;
extern u16 ovl11_D_8016df90[];
extern u16 ovl11_D_8016dfb0[];

void ovl11_80162094(Work11 *arg0, s32 arg1, s32 arg2) {
    s32 pad_sp[2];
    Arr8 tbl = ovl11_D_8016dcfc;
    s32 var_s3;
    Part11 *p;

    arg0->f04 = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f26F = 0;
    arg0->f1F2 = ovl11_D_8016df90[((func_80033604() & 0xFF) >> (func_80033604() & 3)) & 0xF];
    if (D_800c76b0.f19A3C & 0x20) {
        arg0->f1F2 = ovl11_D_8016dfb0[((func_80033604() & 0xFF) >> (func_80033604() & 3)) & 0xF];
    }
    if (!(D_800c76b0.f19A3C & 0x20) && D_800c76b0.f19A76 < 4) {
        arg0->f1F2 += 15;
    }
    p = &arg0->f234[8];
    arg0->f1ED = 13;
    arg0->f1EE = 13;
    arg0->f1EF = 13;
    arg0->f25D = 8;
    arg0->f25C = 0;
    p->f134 = 0x60;
    p->f136 = 0x60;
    p->f138 = 0x200;
    p->f130 = 0;
    p->f132 = 0;
    p->f13A = 0x138;

    arg0->f2B4 = tbl.b[((func_80033604() & 0xFF) >> (func_80033604() & 3)) & 7];
    arg0->f2B6 = 0;
    arg0->f2B5 = 0;
    arg0->f2BE = 0;
    arg0->f2BF = (func_80033604() & 0xF) + 0x10;
    arg0->f2CC = 0;
    arg0->f2CD = 0;
    arg0->f2D2 = 0;
    arg0->f2D5 = 0;
    arg0->f2D6 = 0;
    arg0->f2D7 = 0;
    arg0->f2D8 = 0;

    if (arg0->f08 == 0x11) {
        arg0->f1F2 = 250;
        arg0->f2B6 |= 0x8000;
    }
    if ((((func_80033604() & 0xFF) >> (func_80033604() & 3)) % 3) == 0) {
        arg0->f2B6 |= 0x8000;
        arg0->f2BF = (func_80033604() & 0xF) + 0x20;
    }

    arg0->f134 = -1500;
    arg0->f136 = 500;
    arg0->f138 = 500;
    arg0->f13A = 1500;
    arg0->f12C = 500;
    arg0->f12E = 500;
    arg0->f28A = 500;
    arg0->f284 = 1;
    arg0->f130 = 0;
    arg0->f132 = 0;
    arg0->f00 |= 0x0C000000;

    if (arg0->f08 == 0x13) {
        arg0->f27A = 0xE66;
    }
    if (arg0->f08 == 0x1E) {
        arg0->f27A = 0xE66;
    }
    arg0->f1E8 = 0x01000000;
    if ((arg0->f1AA & 0x3F) == 2) {
        arg0->f1E8 = 0x16000000;
        arg0->f04 = 0x01070000;
        arg0->f2B6 |= 4;
    }
    if ((arg0->f1AA & 0x3F) == 4) {
        arg0->f1E8 = 0x17000000;
        arg0->f04 = 0x01070000;
    }
    if ((arg0->f1AA & 0x3F) == 5) {
        arg0->f1E8 = 0x16000000;
        arg0->f04 = 0x01070000;
        arg0->f1AA = 0x4002;
        arg0->f1F2 = -1;
        arg0->f2B6 |= 4;
        arg0->f234[8].f00 |= 0x4000;
    }
    if ((arg0->f1AA & 0x3F) == 7) {
        arg0->f1E8 = 0x17000000;
        arg0->f04 = 0x01070000;
        arg0->f1AA = 0x4004;
        arg0->f1F2 = -1;
        arg0->f234[8].f00 |= 0x4000;
    }
    if ((arg0->f1AA & 0x3F) == 6) {
        arg0->f04 = 0x01010000;
    }
    if ((arg0->f1AA & 0x3F) == 8) {
        arg0->f1E8 = 0x12000000;
        arg0->f04 = 0x01080000;
    }
    if (arg0->f1AA & 1) {
        arg0->f1E8 = 0x17000000;
        arg0->f136 = 200;
        arg0->f138 = 200;
        arg0->f12C = 200;
        arg0->f12E = 200;
        arg0->f134 = -350;
        arg0->f13A = 350;
        arg0->f1AA |= 0x2000;
        arg0->f00 = (arg0->f00 & 0xF3FFFFFF) | 0x04000000;
        arg0->f1F2 /= 2;
    }
    if ((arg0->f1AA & 0x3F) == 1) {
        arg0->f04 = 0x01020000;
    }
    if ((arg0->f1AA & 0x3F) == 3) {
        arg0->f04 = 0x01000000;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);

    if ((arg0->f1AA & 0x3F) == 10) {
        arg0->f134 = -350;
        arg0->f13A = 350;
        arg0->f04 = 0x010F0000;
        arg0->f2BE = 0;
        arg0->f136 = 0;
        arg0->f138 = 0;
        arg0->f12C = 0;
        arg0->f12E = 0;
        arg0->f1E8 = 0;
        arg0->f26F |= 0x80;
        arg0->f00 = (arg0->f00 & 0xF3FFFFFF) | 0x04000000;
        arg0->f2B6 = (arg0->f2B6 & ~4) | 2;
        arg0->f00 |= 8;
        func_80089d54(arg0, arg0->f22C, arg0->f230, 0x100);
    }
    func_800339dc(&arg0->f208, 0, 0x02580190, 0, &arg0->f234[0].f4C);

    if (arg0->f08 == 0x12) {
        if (func_80033604() & 1) {
            func_800341ec(&arg0->f234[8].f04, arg0->f1A0 + 2, 0, arg0->f1A1 + 0x1E2);
        }
        if (!(func_80033604() & 1)) {
            p = arg0->f234;
            func_800341ec(&p->f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            func_800341ec(&arg0->f234[16].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            func_800341ec(&arg0->f234[1].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            func_800341ec(&arg0->f234[2].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            func_800341ec(&arg0->f234[3].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            func_800341ec(&arg0->f234[4].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            func_800341ec(&arg0->f234[5].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            func_800341ec(&arg0->f234[6].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            func_800341ec(&arg0->f234[7].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            func_800341ec(&arg0->f234[9].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            func_800341ec(&arg0->f234[10].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            func_800341ec(&arg0->f234[11].f04, arg0->f1A0 + 2, 0, arg0->f1A1 + 0x1E2);
            func_800341ec(&arg0->f234[12].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            func_800341ec(&arg0->f234[13].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            func_800341ec(&arg0->f234[14].f04, arg0->f1A0 + 2, 0, arg0->f1A1 + 0x1E2);
        }
    }
    if (arg0->f08 == 0x1F) {
        if (!(arg0->f26B & 0xC0)) {
            s32 r1 = func_80033604();
            s32 r2 = func_80033604();
            var_s3 = ((r1 & 0xFF) + ((r2 & 0xFF) << (func_80033604() & 3))) % 3;
        }
        if (arg0->f26B & 0x3F) {
            var_s3 = (arg0->f26B & 0x3F) - 1;
        }
        func_8008794c(arg0, &arg0->f234[0], var_s3);
        func_8008794c(arg0, &arg0->f234[1], var_s3);
        func_8008794c(arg0, &arg0->f234[2], var_s3);
        func_8008794c(arg0, &arg0->f234[3], var_s3);
        func_8008794c(arg0, &arg0->f234[4], var_s3);
        func_8008794c(arg0, &arg0->f234[5], var_s3);
        func_8008794c(arg0, &arg0->f234[6], var_s3);
        func_8008794c(arg0, &arg0->f234[7], var_s3);
        func_8008794c(arg0, &arg0->f234[9], var_s3);
        func_8008794c(arg0, &arg0->f234[10], var_s3);
        func_8008794c(arg0, &arg0->f234[12], var_s3);
        func_8008794c(arg0, &arg0->f234[13], var_s3);
        func_8008794c(arg0, &arg0->f234[16], var_s3);
    }
    if (arg0->f1AA & 0x80) {
        ovl11_80167910(arg0);
    }
    arg0->f234[15].f00 = 0;
    arg0->f234[16].f00 = 0;
    D_800c76b0.f18298[arg0->f08 - 0x10] = (void *)ovl11_8016c0b4;
    D_800c76b0.f18398[arg0->f08 - 0x10] = (void *)ovl11_8016caf8;
}
