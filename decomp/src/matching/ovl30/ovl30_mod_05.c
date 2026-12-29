/* Merged Pure-C TU: ovl30/ovl30_mod_05 (35 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 f00;
    u8 pad01[5];
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 pad0A[4];
    s16 f0E;
    s8 f10;
    s8 f11;
    u8 pad12[0xA];
    u8 f1C;
    u8 pad1D;
    s16 f1E;
    s16 f20;
    s16 f22;
} Sub2B4;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x1D8];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[0xC];
    s16 f1F2;
    u8 pad1F4[0x7A];
    u8 f26E;
    u8 pad26F[0x45];
    Sub2B4 f2B4;
} Work;
typedef struct {
    u8 pad00[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x19C72 - 0x19A40];
    s16 f19C72;
} GState;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x52];
    s16 f52;
    u8 pad54[0x124];
} Part30;
typedef struct {
    u8 pad0[0x28];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
    u8 pad34[0x200];
    Part30 *f234;
    u8 pad238[0x36];
    u8 f26E;
    u8 pad26F[0x69];
    u8 f2D8;
    u8 f2D9;
    s16 f2DA;
} Work30;
typedef struct {
    u8 pad0[0x19AA8];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AA8;
    s32 f19AAC;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AB0;
} GameState;
typedef struct {
    u8 pad00[4];
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    s16 rot_y;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u18;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f_19AA8;
    s32 f_19AAC;
    s32 f_19AB0;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    u8 pad1[6];
    s16 unk32;
} S_800e1130;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} Entry30;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x16];
    u16 f4E;
    u16 pad50;
    u16 f52;
    u16 pad54;
    u16 f56;
    u8 pad58[0x120];
} Part;
typedef struct {
    u8 pad00[0x2A];
    s16 x;
    u8 pad2C[6];
    s16 z;
    u8 pad34[0x200];
    Part *parts;
} Work_u30;
typedef struct {
    u8 a;
    u8 b;
    u16 c;
    u16 d;
} Entry6;
typedef struct { u8 pad[4]; s8 f4; s8 f5; s8 f6; s8 f7; } D_Struct;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x21C];
    s32 f224;
    s32 f228;
    u8 pad22c[0x24];
    void *f250;
} StructE1130;
typedef struct {
    u8 pad0[0x224];
    s32 f224;
    s32 f228;
} OtherS;
typedef struct {
    u8 pad00[0x4C];
    s32 f4C;
    s32 f50;
    u8 pad54[0x124];
} Part_u34;
typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    u8 pad30[0x1C2];
    s16 f1F2;
    u8 pad1F4[0x40];
    Part_u34 *parts;
    u8 pad238[0x37];
    u8 f26F;
} Work_u34;

extern u8 ovl30_D_80167d98[];
extern u8 ovl30_D_80167dac[];
extern u8 ovl30_D_80167f98[];
extern u8 ovl30_D_80167fac[];
extern u8 ovl30_D_80167db0[];
extern s32 D_800e9028;
extern u16 ovl30_D_80167d80[];
extern s32 ovl30_D_80167fc0;
extern void (*ovl30_D_80167fd4[])(void *, s32, s32);
extern u8 ovl30_D_80167fe4[];
extern void (*ovl30_D_80167fe8[])(s32, void *);
extern s8 ovl30_D_80167d6a;
extern s8 ovl30_D_80167d6b;

extern void ovl30_80162114(Work *, s32, s32);
extern s32 func_800334c8();
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80035b84(void *);
extern s32 func_8006568c();
extern s32 func_8003331c();
extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 func_80052d10();
extern s32 func_80032e74();
extern s32 func_80066288();
extern s32 func_80033024(void *, void *, s32);
s32 ovl30_801671cc(s32 arg0);
s32 ovl30_8016721c(s32 arg0);
void ovl30_80167374(void *arg0, s32 arg1, u8 arg2);
void ovl30_8016747c(Work_u30 *arg0, u8 arg1, u8 arg2, SVECTOR *arg3);

void ovl30_801650e0(Work *arg0, s32 arg1, s32 arg2) {
    extern void func_80077d18(s32, Work *);
    extern GState D_800c76b0;
    extern void (*ovl30_D_80167f4c[])(Work *, s32, s32);

    SVECTOR sv;
    Sub2B4 *sub = &arg0->f2B4;

    ovl30_D_80167f4c[arg0->f04.b.b1 - 1](arg0, arg1, arg2);
    sub->f10 = 2;
    sub->f11 = 0;
    if (arg0->f04.b.b1 != 0x10) {
        func_80077d18(2, arg0);
    }
    if (arg0->f04.b.b1 != 1) {
        u8 a = ovl30_D_80167dac[(u8)(arg0->f26E % 3)];
        u8 b = ovl30_D_80167d98[arg0->f04.b.b1 - 1];
        sv.vx = 0x12C;
        sv.vy = 0;
        sv.vz = 0;
        ovl30_8016747c(arg0, a, b, &sv);
        sv.vx = -0x64;
        ovl30_8016747c(arg0, a, b, &sv);
    }
    if (D_800c76b0.f19C72 < 0x14) {
        arg0->f04.w = (sub->f06 << 16) + (sub->f07 << 8) + sub->f08 + 0x01000000;
        ovl30_80162114(arg0, arg1, arg2);
        return;
    }
    if (sub->f09 != 0) {
        arg0->f04.w = (sub->f06 << 16) + (sub->f07 << 8) + sub->f08 + 0x01000000;
        ovl30_80162114(arg0, arg1, arg2);
        return;
    }
    if (sub->f1C != 0) {
        arg0->f04.w = (sub->f06 << 16) + (sub->f07 << 8) + sub->f08 + 0x01000000;
        ovl30_80162114(arg0, arg1, arg2);
        return;
    }
    {
        s32 thresh = (D_800c76b0.f19A3C & 0x20) ? 0x1F4 : 0x258;
        if (arg0->f1F2 >= thresh) {
            sub->f0E -= ovl30_D_80167f98[arg0->f04.b.b1 - 1];
            if (sub->f0E <= 0) {
                *((s8 *)arg0 + 0x2C0) = 0;
                sub->f0E = 0x28;
                sub->f1C = 1;
                arg0->f04.w = 0x01080000;
                arg0->f1E0 = sub->f1E;
                arg0->f1E2 = sub->f20;
                arg0->f1E4 = sub->f22;
                sub->f06 = arg0->f04.b.b1;
                sub->f07 = arg0->f04.b.b2;
                sub->f08 = arg0->f04.b.b3;
                return;
            }
            arg0->f04.w = (sub->f06 << 16) + (sub->f07 << 8) + sub->f08 + 0x01000000;
            ovl30_80162114(arg0, arg1, arg2);
            return;
        } else {
            sub->f0E -= ovl30_D_80167fac[arg0->f04.b.b1 - 1];
            if (sub->f0E <= 0) {
                *((s8 *)arg0 + 0x2C0) = 0;
                sub->f0E = 0x28;
                if (arg0->f2B4.f00 == 0) {
                    sub->f1C = 1;
                    arg0->f04.w = 0x01090000;
                    arg0->f1E0 = sub->f1E;
                    arg0->f1E2 = sub->f20;
                    arg0->f1E4 = sub->f22;
                    sub->f06 = arg0->f04.b.b1;
                    sub->f07 = arg0->f04.b.b2;
                    sub->f08 = arg0->f04.b.b3;
                    return;
                }
            }
            arg0->f04.w = (sub->f06 << 16) + (sub->f07 << 8) + sub->f08 + 0x01000000;
            ovl30_80162114(arg0, arg1, arg2);
            return;
        }
    }
}

s32 ovl30_80165374(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80089d54();

    void *temp_s3;

    temp_s3 = arg0 + 0x2B4;
    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        (*(u8 *)((s8 *)(temp_s3) + (6))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
        (*(u8 *)((s8 *)(temp_s3) + (7))) = (u8) (*(u8 *)((s8 *)(arg0) + (6)));
        (*(u8 *)((s8 *)(temp_s3) + (8))) = (u8) (*(u8 *)((s8 *)(arg0) + (7)));
    }
    return func_80032b5c(arg0, 0);
}

void ovl30_80165410(void) {

}

void ovl30_80165418(void *arg0) {
    (*(s8 *)((s8 *)(arg0) + (0x2D8))) = 1;
}

void ovl30_80165424(void *arg0) {
    extern s32 func_80033604(void);

    u8 *p = ovl30_D_80167db0;
    u32 r = func_80033604() & 3;
    u32 idx = ((u8)((*(u8 *)((s8 *)(arg0) + (0x26E))) % 3) * 4) + r;
    ovl30_80167374(
        arg0,
        p[idx],
        ovl30_D_80167d98[(*(u8 *)((s8 *)(arg0) + (5))) - 1]
    );
}

void ovl30_801654b0(void *arg0) {
    extern s32 func_80033604();

    s32 temp_s3;
    u32 var_s0;
    u32 var_s1;
    u8 temp_a1;

    temp_a1 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_a1 == 0x10) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2BF))) == 0) {
            (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 0x1EU;
            goto block_3;
        }
    } else {
block_3:
        temp_s3 = ((((*(u8 *)((s8 *)(arg0) + (0x26E))) % 3) & 0xFF) != 0) * 4;
        if ((temp_a1 == 0xA) || (var_s1 = 3, (temp_a1 == 0x10))) {
            var_s1 = 6;
        }
        var_s0 = 0;
        if (var_s1 != 0) {
            do {
                var_s0 += 1;
                ovl30_80167374(arg0, ovl30_D_80167db0[(temp_s3 + (func_80033604() & 0xFF)) & 7], 2);
            } while (var_s0 < var_s1);
        }
    }
}

void ovl30_80165598(void *arg0) {
    extern s32 func_80033604();

    s32 temp_s1;
    u32 i;

    temp_s1 = ((((*(u8 *)((s8 *)(arg0) + (0x26E))) % 3) & 0xFF) != 0) * 4;
    if ((*(u8 *)((s8 *)(arg0) + (4))) == 2) {
        for (i = 0; i < 3U; i++) {
            ovl30_80167374(arg0, ovl30_D_80167db0[temp_s1 + (func_80033604() & 7)], 4);
        }
    } else {
        for (i = 0; i < 4U; i++) {
            ovl30_80167374(arg0, ovl30_D_80167db0[temp_s1 + (func_80033604() & 7)], 5);
        }
    }
}

void ovl30_80165688(void *arg0) {
    extern s32 func_80033604();

    if (*(u8 *)((u8 *)arg0 + 4) == 2) {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0xF;
        ovl30_80167374(arg0, ovl30_D_80167db0[(func_80033604() & 3) + 8], 4);
        ovl30_80167374(arg0, ovl30_D_80167db0[(func_80033604() & 3) + 8], 4);
    } else {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0x2D;
        ovl30_80167374(arg0, ovl30_D_80167db0[(func_80033604() & 3) + 8], 4);
        ovl30_80167374(arg0, ovl30_D_80167db0[(func_80033604() & 3) + 8], 4);
        ovl30_80167374(arg0, ovl30_D_80167db0[(func_80033604() & 3) + 8], 8);
    }
}

void ovl30_8016578c(Work30 *arg0) {
    extern s16 func_80032d14(s16, s16, s16, s16);
    extern u32 func_80033604(void);
    extern void func_80037780(s32, s16, void *, SVECTOR *);
    extern GameState D_800c76b0;

    SVECTOR sv0;
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;
    s16 ang;

    switch (arg0->f2D8) {
    case 0:
        break;
    case 1:
        arg0->f2D8 = 2;
        arg0->f2D9 = 0;
        arg0->f2DA = func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, D_800c76b0.f19AA8.h.lo, D_800c76b0.f19AB0.h.lo);
    case 2:
        sv0.vx = 0;
        ang = arg0->f2DA;
        sv0.vz = 0;
        sv0.vy = ang;
        func_80040e58(&sv0, &mtx);
        sv0.vx = -(arg0->f2D9 * 100);
        sv0.vy = 200;
        func_8004276c(&mtx, &sv0, &sv1);

        sv0.vx = -100;
        sv0.vy = -500;
        sv0.vz = 0;
        if ((u8)(arg0->f26E % 3) == 0) {
            sv0.vy = 500;
        }
        func_8004276c(&mtx, &sv0, &sv2);

        {
            Part30 *p = arg0->f234;
            sv0.vx = arg0->f28.h.lo + sv1.vx;
            sv0.vy = p[9].f52 + sv1.vy;
            sv0.vz = arg0->f30.h.lo + sv1.vz;
        }
        func_80037780(((0x65C - (arg0->f2D9 * 0x24)) - (func_80033604() & 0xFF)) | 0x10000, ang, &D_800e9028, &sv0);
        arg0->f2D9++;

        sv0.vx = (sv2.vx + (arg0->f28.h.lo + sv1.vx)) - ((func_80033604() & 0xFF) - 0x80);
        sv0.vz = (sv2.vz + (arg0->f30.h.lo + sv1.vz)) - ((func_80033604() & 0xFF) - 0x80);
        {
            s32 r = func_80033604();
            func_80037780(((1 - (r & 1)) << 16) | ((0x65C - (arg0->f2D9 * 0x24)) - (func_80033604() & 0xFF)), ang, &D_800e9028, &sv0);
        }
        if (arg0->f2D9 == 1) {
            s16 ang2 = ang + 0x800;
            func_80037780(0x217D0, ang2, &D_800e9028, &sv0);
            func_80037780(0x20C18, ang2, &D_800e9028, &sv0);
        }
        arg0->f2D9++;

        sv0.vx = arg0->f28.h.lo + sv1.vx + (u16)sv2.vx * 2;
        sv0.vz = arg0->f30.h.lo + sv1.vz + (u16)sv2.vz * 2;
        func_80037780(((0x65C - (arg0->f2D9 * 0x24)) - (func_80033604() & 0xFF)) | 0x10000, ang, &D_800e9028, &sv0);
        arg0->f2D9++;

        sv0.vx = (arg0->f28.h.lo + sv1.vx + sv2.vx * 3) - ((func_80033604() & 0xFF) - 0x80);
        sv0.vz = (arg0->f30.h.lo + sv1.vz + sv2.vz * 3) - ((func_80033604() & 0xFF) - 0x80);
        {
            s32 r = func_80033604();
            func_80037780(((1 - (r & 1)) << 16) | ((0x65C - (arg0->f2D9 * 0x24)) - (func_80033604() & 0xFF)), ang, &D_800e9028, &sv0);
        }
        arg0->f2D9++;

        sv0.vx = arg0->f28.h.lo + sv1.vx + (u16)sv2.vx * 4;
        sv0.vz = arg0->f30.h.lo + sv1.vz + (u16)sv2.vz * 4;
        func_80037780(((0x65C - (arg0->f2D9 * 0x24)) - (func_80033604() & 0xFF)) | 0x10000, ang, &D_800e9028, &sv0);
        arg0->f2D9++;

        sv0.vx = (arg0->f28.h.lo + sv1.vx + sv2.vx * 5) - ((func_80033604() & 0xFF) - 0x80);
        sv0.vz = (arg0->f30.h.lo + sv1.vz + sv2.vz * 5) - ((func_80033604() & 0xFF) - 0x80);
        {
            s32 r = func_80033604();
            func_80037780(((1 - (r & 1)) << 16) | ((0x65C - (arg0->f2D9 * 0x24)) - (func_80033604() & 0xFF)), ang, &D_800e9028, &sv0);
        }
        arg0->f2D9++;

        sv0.vx = arg0->f28.h.lo + sv1.vx + sv2.vx * 6;
        sv0.vz = arg0->f30.h.lo + sv1.vz + sv2.vz * 6;
        func_80037780(((0x65C - (arg0->f2D9 * 0x24)) - (func_80033604() & 0xFF)) | 0x10000, ang, &D_800e9028, &sv0);
        arg0->f2D9++;

        sv0.vx = (arg0->f28.h.lo + sv1.vx + sv2.vx * 7) - ((func_80033604() & 0xFF) - 0x80);
        sv0.vz = (arg0->f30.h.lo + sv1.vz + sv2.vz * 7) - ((func_80033604() & 0xFF) - 0x80);
        {
            s32 r = func_80033604();
            func_80037780(((1 - (r & 1)) << 16) | ((0x65C - (arg0->f2D9 * 0x1E)) - (func_80033604() & 0xFF)), ang, &D_800e9028, &sv0);
        }
        if (arg0->f2D9++ >= 0x11) {
            arg0->f2D8 = 0;
        }
        break;
    }
}

s32 ovl30_80165e14(void *arg0, s16 arg1) {
    s16 temp_a3;
    s32 var_a2;
    s16 var_t0;
    s32 var_v0;
    u16 temp_t1;
    s32 cur;
    s32 step;

    temp_t1 = (*(u16 *)((s8 *)(arg0) + (0x66)));
    temp_a3 = (*(u16 *)((s8 *)(arg0) + (0x2B6))) - (temp_t1 & 0xFFF);
    var_t0 = temp_a3;
    var_a2 = temp_a3;
    if (temp_a3 < 0) {
        var_a2 = -temp_a3;
    }
    step = arg1;
    if (var_a2 >= step) {
        var_v0 = temp_a3;
        if (var_v0 < 0) {
            var_v0 = -var_v0;
        }
        if (var_v0 >= 0x800) {
            var_t0 = -temp_a3;
        }
        cur = (s16)temp_t1;
        if (var_t0 > 0) {
            (*(u16 *)((s8 *)(arg0) + (0x66))) = cur + step;
        } else {
            (*(u16 *)((s8 *)(arg0) + (0x66))) = cur - step;
        }
        return 0;
    }
    return 1;
}

#define ABS(x) ((x) < 0 ? -(x) : (x))
void ovl30_80165e90(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c(void *, s32);
    extern void func_80032bd8(void *, s32, s32);
    extern u32 func_80033604(void);
    extern s32 func_80033648(void *);
    extern s32 func_80077d18();
    extern s32 func_80089d54();
    extern void ovl30_80167c1c(void *);
    extern void (*ovl30_D_80167f4c[])(u8 *, s32, s32);

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        s32 idx;
        u16 val;
        *(u8 *)(arg0 + 6) = 1;
        *(s32 *)(arg0 + 0x1E8) = 0x04000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        idx = func_8006568c(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32));
        val = ovl30_D_80167d80[idx & 0xFF];
        *(s16 *)(arg0 + 0x1F4) = 0x2D;
        *(u8 *)(arg0 + 0x207) = 2;
        *(u16 *)(arg0 + 0x2B6) = val;
        *(s8 *)(arg0 + 0x206) = (val & 0x3FF) != 0;
        ovl30_D_80167f4c[(s32)*(u8 *)(arg0 + 5) - 1](arg0, arg1, arg2);
        *(u8 *)(arg0 + 0x2BD) = 0;
        func_80077d18(0xA, arg0);
        *(u8 *)(arg0 + 0x25C) |= 1;
        break;
    }
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(u8 *)(arg0 + 6) = 2;
            *(s32 *)(arg0 + 0x1E8) = 0x02000F00;
            func_800334c8(arg0, arg1, arg2, 0);
            func_80089d54(arg0, arg1, arg2, 0x100);
            *(u32 *)arg0 |= 4;
        } else {
            func_80032b5c(arg0, 0);
        }
        break;
    case 2: {
        s32 diff, ad;
        ovl30_80165e14(arg0, 0x10);
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        diff = *(s16 *)(arg0 + 0x2B6) - (*(u16 *)(arg0 + 0x66) & 0xFFF);
        if ((*(u32 *)(arg0 + 0x1AC) & 1) && (({ if (diff < 0) { if (((u32)diff << 1) & 1U) { s32 t0 = *(s32 *)(arg0 + 4); s32 t1 = *(s32 *)(arg0 + 8); s32 t2 = *(s32 *)(arg0 + 12); s32 t3 = *(s32 *)(arg0 + 16); *(s32 *)(arg0 + 0x1E8) = diff + (t0 ^ t1) + (t2 ^ t3); } ad = -diff; } else { ad = diff; } ad; }) < 0x400)) {
            *(u8 *)(arg0 + 6) = 3;
            *(s32 *)(arg0 + 0x1E8) = 0x11000F00;
            func_800334c8(arg0, arg1, arg2, 0);
            func_80089d54(arg0, arg1, arg2, 0x100);
            func_80077d18(0xC, arg0);
        } else {
            func_80033648(arg0);
            func_80032b5c(arg0, 0);
        }
        break;
    }
    case 3:
        ovl30_80165e14(arg0, 0x18);
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        if (**(u32 **)(arg0 + 0x214) & 0x10000) {
            *(u8 *)(arg0 + 6) = 4;
            *(s32 *)(arg0 + 0x1E8) = 0x12000F00;
        }
        break;
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(s8 *)(arg0 + 0x1EA) = 0xF;
        }
        if (**(u32 **)(arg0 + 0x214) & 0x10000) {
            if (--*(s8 *)(arg0 + 0x207) == 0) {
                *(u8 *)(arg0 + 6) = 5;
                *(s32 *)(arg0 + 0x1E8) = 0x13000F00;
                *(u32 *)arg0 |= 0x4A;
            }
        }
        break;
    case 5:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (**(u32 **)(arg0 + 0x214) & 0x10000) {
            *(u8 *)(arg0 + 6) = 6;
            *(s16 *)(arg0 + 0x1E0) = 0xDC;
            *(s16 *)(arg0 + 0x1E2) = -0x3E8;
            *(u8 *)(arg0 + 0x207) = 0;
            *(u8 *)(arg0 + 0x2BD) = 1;
            *(u32 *)arg0 |= 0x400;
        }
        break;
    case 6: {
        s32 lim;
        if (*(s8 *)(arg0 + 0x207) == 0) {
            if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
                *(u8 *)(arg0 + 0x207) = 1;
            }
        }
        func_80032bd8(arg0, 0, 0);
        *(s16 *)(arg0 + 0x1E2) += 0xA0;
        lim = (*(s8 *)(arg0 + 0x206) != 0) ? -0x5DC : -0x640;
        if (*(s16 *)(arg0 + 0x1E2) > 0 && lim < *(s32 *)(arg0 + 0x2C)) {
            *(u8 *)(arg0 + 6) = 7;
            *(s32 *)(arg0 + 0x2C) = lim;
            *(s32 *)(arg0 + 0x1E8) = 0x0F000100;
            func_80077d18((*(s8 *)(arg0 + 0x206) != 0) ? 9 : 8, arg0);
        }
        break;
    }
    case 7:
        if (func_80089d54(arg0, arg1, arg2, 0x800) != 0) {
            *(u8 *)(arg0 + 6) = 8;
            *(s16 *)(arg0 + 0x1E2) = -0x384;
            *(s32 *)(arg0 + 0x1E8) = 0x14000300;
            func_80077d18(6, arg0);
            func_80035b84(arg0);
        }
        break;
    case 8:
        func_80089d54(arg0, arg1, arg2, 0x400);
        func_80032bd8(arg0, 0, 0);
        *(s16 *)(arg0 + 0x1E2) += 0xA0;
        if (*(s16 *)(arg0 + 0x1E2) >= 0) {
            *(u8 *)(arg0 + 6) = 9;
            func_80077d18(0xE, arg0);
        }
        break;
    case 9:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            *(u8 *)(arg0 + 6) = 0xA;
        }
        break;
    case 10:
        *(s32 *)(arg0 + 0x2C) -= 0xB4;
        if (*(s32 *)(arg0 + 0x2C) < -0x32C8) {
            *(u8 *)(arg0 + 6) = 0xB;
        }
        break;
    case 11:
        *(u8 *)(arg0 + 6) = 0xC;
        break;
    }
    if (*(u8 *)(arg0 + 6) < 0xCU) {
        if (*(u8 *)(arg0 + 0x2BD) == 0) {
            if ((0x8000 >> (func_80033604() & 0xF)) & 1) {
                ovl30_80167374(arg0, ovl30_D_80167dac[*(u8 *)(arg0 + 0x26E) % 3U], 0);
            }
        } else if (*(s32 *)(arg0 + 0x2C) >= -0x270F && ((0x17E4 >> (func_80033604() & 0xF)) & 1)) {
            ovl30_80167374(arg0, 1, 9);
            if ((0x17E4 >> (func_80033604() & 0xF)) & 1) {
                ovl30_80167374(arg0, 2, 9);
            }
        }
    }
    ovl30_80167c1c(arg0);
}

void ovl30_801664bc(void *arg0) {
    ((s32 (*)()) (&ovl30_D_80167fc0)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl30_801664f0(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2C4))) = 1;
        (*(s8 *)((s8 *)(arg0) + (0x2C5))) = 1;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x10130F00;
        (*(s16 *)((s8 *)(arg0) + (0x272))) = 0;
        (*(s32 *)(arg0)) |= 0x400;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 1;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 1) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void ovl30_80166550(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032bd8();
    extern f32 func_80077d18();
    extern s32 func_80089d54();
    extern s32 ovl30_80167c1c();

    s16 temp_v1_2;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s16 *)((u8 *)arg0 + 0x1E2) = 0x2EE;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0;
        *(s8 *)((u8 *)arg0 + 0x207) = 0;
        *(s32 *)arg0 &= ~0x400;
    case 1:
        func_80032bd8(arg0, 0, 0);
        if ((*(s32 *)((u8 *)arg0 + 0x2C) + 0x3B6) >= *(s16 *)((u8 *)arg0 + 0x25E) && *(s8 *)((u8 *)arg0 + 0x207) == 0) {
            func_80077d18(8, arg0);
            *(s8 *)((u8 *)arg0 + 0x207) = 1;
            *(s8 *)((u8 *)arg0 + 0x2CF) = 0x1D;
            *(s8 *)((u8 *)arg0 + 0x2CE) = 0xA;
        }
        temp_v1_2 = *(s16 *)((u8 *)arg0 + 0x25E);
        if ((*(s32 *)((u8 *)arg0 + 0x2C) + 0xC8) >= temp_v1_2) {
            *(u8 *)((u8 *)arg0 + 6) = 2;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x0E000000;
            *(s32 *)((u8 *)arg0 + 0x2C) = temp_v1_2;
            func_80089d54(arg0, arg1, arg2, 0x100);
        }
        break;
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(u8 *)((u8 *)arg0 + 6) = 3;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0xF00;
        }
        break;
    case 3:
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (*(s16 *)((u8 *)arg0 + 0x270) == 2) {
            *(s8 *)((u8 *)arg0 + 5) = 2;
            *(u16 *)((u8 *)arg0 + 6) = 0;
        }
        break;
    }
    ovl30_80167c1c(arg0);
}

void ovl30_801666e4(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80033648();
    extern f32 func_80077d18();
    extern s32 func_80089d54();
    extern s32 ovl30_80167c1c();
    extern s16 ovl30_D_80167d6c;

    s32 temp_s1;
    s32 a1;
    if (*(u8 *)((s8 *)arg0 + 6) == 0) {
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x07000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        *(s8 *)((s8 *)arg0 + 0x207) = 0;
        return;
    }
    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        *(s8 *)((s8 *)arg0 + 5) = 3;
        *(s16 *)((s8 *)arg0 + 6) = 0;
    }
    func_80032b5c(arg0, 0);
    func_80033648(arg0);
    if ((**(s32 **)((s8 *)arg0 + 0x214) & 0x10000) && (*(u8 *)((s8 *)arg0 + 7) == 0)) {
        *(u8 *)((s8 *)arg0 + 7) = 1;
        func_80077d18(3, arg0);
        *(s8 *)((s8 *)arg0 + 0x207) = 0xF;
    }
    temp_s1 = ovl30_D_80167d6c;
    a1 = temp_s1 + 1;
    if (*(s8 *)((s8 *)arg0 + 0x207) != 0) {
        ovl30_80167374(arg0, a1 & 0xFF, 1);
        ovl30_80167374(arg0, (temp_s1 + 3) & 0xFF, 1);
        *(s8 *)((s8 *)arg0 + 0x207) -= 1;
    }
    ovl30_80167c1c(arg0);
}

void ovl30_80166834(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032bd8();
    extern f32 func_80077d18();
    extern s32 func_80089d54();
    extern s32 ovl30_80167c1c();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = -0x2EE;
        
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x100);
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 3) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0D000F00;
        }
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x10000) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
            (*(s8 *)((s8 *)(arg0) + (0x207))) = 0;
            (*(s8 *)((s8 *)(arg0) + (0x2BD))) = 1;
            func_80077d18(6, arg0);
        }
        break;
    case 3:
        func_80032bd8(arg0, 0, 0);
        if (((*(s8 *)((s8 *)(arg0) + (0x207))) == 0) && (func_80089d54(arg0, arg1, arg2, 0x100) != 0)) {
            (*(s8 *)((s8 *)(arg0) + (0x207))) = 1;
            (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x400);
        }
        if ((*(s32 *)((s8 *)(arg0) + (0x2C))) < -0x2328) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 4;
            (*(u16 *)((s8 *)(arg0) + (6))) = 0;
        }
        break;
    }
    ovl30_80167c1c(arg0);
}

void ovl30_801669a8(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    (*(s16 *)((s8 *)(arg0) + (0x272))) = 1;
}

void ovl30_801669f4(void *arg0, s32 arg1, s32 arg2) {
    ovl30_D_80167fd4[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg2, arg1);
}

void ovl30_80166a30(Work_u18 *arg0) {
    extern void func_80032b5c(Work_u18 *, s32);
    extern void func_80077adc(s32, void *);
    extern s32 func_80089d54(Work_u18 *, s32, s32, s32);

    s32 s2 = arg0->f1A4;
    s32 s1 = arg0->f218;
    s32 a0;

    switch (((u8 *)arg0)[6]) {
    case 0:
        ((u8 *)arg0)[6] = 1;
        arg0->f1E0 = 600;
        a0 = ((u8 *)arg0)[5];
        arg0->f1E4 = 0;
        arg0->f1E2 = 0;
        arg0->f25C |= 1;
        arg0->f1E8 = ((a0 + 3) << 24) + 0xF00;
        if (a0 == 0) {
            arg0->f1F4 = 0x800;
        } else {
            arg0->f1F4 = 0;
        }
        func_80077adc((((a0 & 1) + 1) << 16) | 0x04000001, &arg0->f28);
    case 1:
        if (func_80089d54(arg0, s2, s1, 0x100) != 0) {
            arg0->f04 = 0x01000000;
            arg0->f25C &= ~1;
            arg0->f26F &= ~0x80;
        }
        func_80032b5c(arg0, arg0->f1F4 - arg0->rot_y);
        arg0->f1E0 -= 90;
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    }
}

void ovl30_80166b54(void *arg0) {
    extern f32 func_80077adc();
    extern s32 func_80089d54();

    s32 temp_a1;
    s32 temp_a2;
    s32 temp_v1;
    void *temp_a0;
    u8 *temp_v1_2;

    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x1A4)));
    temp_a2 = (*(s32 *)((s8 *)(arg0) + (0x218)));
    if ((*(u8 *)((s8 *)(arg0) + (6))) != 0) {
        if (func_80089d54(arg0, temp_a1, temp_a2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(u8 *)((s8 *)(arg0) + (0x25C))) &= 0xFE;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) &= 0x7F;
            return;
        }
    } else {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 1;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = ((((*(u8 *)((s8 *)(arg0) + (5))) + 1) << 0x18) + 0xF00);
        func_80089d54(arg0, temp_a1, temp_a2, 0x100);
        func_80077adc((((*(s16 *)((s8 *)(arg0) + (0x1F4))) + 1) << 0x10) | 0x04000001, (u8 *)arg0 + 0x28);
    }
    temp_a0 = (*(void **)((s8 *)(arg0) + (0x250)));
    temp_v1 = ((u32) *(*(u32 **)((s8 *)(temp_a0) + (0x214))) >> 0x14) & 0xF;
    if (temp_v1 != 0) {
        temp_v1_2 = (*(u8 **)((s8 *)(temp_a0) + (0x234))) + (ovl30_D_80167fe4[temp_v1 - 1] * 0x178);
        (*(s32 *)((s8 *)(arg0) + (0x28))) = (*(s32 *)(temp_v1_2 + 0x4C));
        (*(s32 *)((s8 *)(arg0) + (0x30))) = (*(s32 *)(temp_v1_2 + 0x54));
    }
}

void ovl30_80166c5c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    s8 *p250; u32 i; s32 off; s8 *p; s8 *q;
    p250 = *(s8 **)((s8 *)arg0 + 0x250);
    switch (*(u8 *)((s8 *)arg0 + 5)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 5) = 1;
        *(s16 *)((s8 *)arg0 + 0x1F2) = -1;
        *(u8 *)((s8 *)arg0 + 0x25C) |= 1;
        *(s32 *)((s8 *)arg0 + 0x1E8) = ((*(u8 *)(p250 + 0x1E9) - 1) << 0x10) + 0x06000F00;
        func_80052bd0(8, 0);
        func_80052c6c(0x14, 0xFA, 4);
        func_80052d10(0x23, 0xFA, 0x3C, 0x18);
        func_80052bd0(3, 0x1E);
        func_80052bd0(2, 0x28);
        func_80052bd0(3, 0x3C);
        func_80052c6c(8, 0xFA, 0x3C);
        func_80052c6c(0x23, 0x50, 0x44);
        func_80052bd0(2, 0x44);
        func_80052bd0(2, 0x4B);
        func_80052bd0(3, 0x50);
        func_80052bd0(3, 0x64);
        func_80052c6c(6, 0xFA, 0x64);
        func_80052bd0(2, 0x6A);
        func_80052c6c(8, 0xFA, 0x6E);
        func_80052d10(0x3C, 0xFA, 0, 0x76);
    case 1:
        *(u16 *)((s8 *)arg0 + 0x66) += 0x800;
        func_8003331c(arg0, arg1, arg2, 0);
        *(u16 *)((s8 *)arg0 + 0x66) -= 0x800;
        *(u8 *)((s8 *)arg0 + 5) += func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    }
    if (**(s32 **)((s8 *)arg0 + 0x214) & 0x10000) {
        ovl30_80167374(arg0, 8, 0);
        
        *(s32 *)(*(s8 **)((s8 *)arg0 + 0x234) + 0xBC0) &= ~1;
        if (*(u8 *)((s8 *)arg0 + 8) & 1) {
            for (i = 15; i < 19U; i++) {
                q = *(s8 **)((s8 *)arg0 + 0x234) + i * 0x178;
                *(s32 *)q &= ~1;
            }
        }
        q = *(s8 **)((s8 *)arg0 + 0x234);
        *(s32 *)(q + 0x130) = 0x40;
        *(s32 *)(q + 0x134) = 0x101020;
        *(s32 *)q |= 0x80;
        { s8 *p1 = *(s8 **)((s8 *)arg0 + 0x234);
        q = p1 + 0xD38;
        *(s32 *)(p1 + 0xD38) |= 0x80;
        *(s32 *)(q + 0x130) = 0x40;
        *(s32 *)(q + 0x134) = 0x101020; }
        { s8 *p2 = *(s8 **)((s8 *)arg0 + 0x234);
        q = p2 + 0x1318;
        *(s32 *)(p2 + 0x1318) |= 0x80;
        *(s32 *)(q + 0x130) = 0x40;
        *(s32 *)(q + 0x134) = 0x101020; }

    }
}

void ovl30_80166eec(void) {

}

void ovl30_80166ef4(s32 arg0, void *arg1) {
    ovl30_D_80167fe8[(*(u8 *)((s8 *)(arg1) + (0x10)))](arg0, arg1);
}

void ovl30_80166f28(s32 arg0, void *arg1) {
    extern s32 func_80033604();
    extern GlobalC76B0 D_800c76b0;

    switch (*(u8 *)((u8 *)arg1 + 0x11)) {
    case 0:
        *(u8 *)((u8 *)arg1 + 0x11) = 1;
        ovl30_D_80167d6a = -7;
    case 1:
        if (ovl30_801671cc(func_80033604() & 3) > 0) {
            *(u8 *)((u8 *)arg1 + 0x11) = 2;
        }
        break;
    case 2:
        if (ovl30_801671cc((s16)(-(func_80033604() & 3))) < 0) {
            *(u8 *)((u8 *)arg1 + 0x11) = 3;
            *(u8 *)((u8 *)arg1 + 0x12) = (func_80033604() & 3) * 0x1E + 1;
        }
        break;
    case 3:
        if (--(*(u8 *)((u8 *)arg1 + 0x12)) == 0) {
            *(u8 *)((u8 *)arg1 + 0x11) = 1;
        }
        break;
    }
    if (func_80032e74(arg0, D_800c76b0.f_19AA8, D_800c76b0.f_19AB0, 1) > 0) {
        ovl30_8016721c(2);
    } else {
        ovl30_8016721c(-2);
    }
}

void ovl30_80167064(s32 arg0, s32 arg1) {
    extern s32 func_80033604();

    s16 temp_s1;
    s32 r;
    s32 temp_s0;

    if ((*(u8 *)((s8 *)(arg1) + (0x12))) == 0) {
        temp_s1 = (func_80033604() & 7) - 3;
        r = func_80033604() & 3;
        if ((((u32)r << 1) & 1U) != 0) {
            r = r + 1;
        }
        r &= 0xFF;
        temp_s0 = r;
        if (temp_s0 & 1) {
            ovl30_801671cc(temp_s1);
        }
        if (temp_s0 & 2) {
            ovl30_8016721c(temp_s1);
        }
        (*(u8 *)((s8 *)(arg1) + (0x12))) = (*(u8 *)((s8 *)(arg1) + (0x11))) * (func_80033604() & 7);
    } else {
        (*(u8 *)((s8 *)(arg1) + (0x12))) -= 1;
    }
}

s32 ovl30_8016710c(s32 arg0, s32 arg1) {
    u8 temp_v0;
    u8 temp_v0_2;
    u8 temp_v1;
    void *temp_a1;

    temp_v1 = (*(u8 *)((s8 *)(arg1) + (0x11)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg1) + (0x11))) = 1U;
        (*(u8 *)((s8 *)(arg1) + (0x12))) = 0U;
        
    case 1:
        temp_v0 = (*(u8 *)((s8 *)(arg1) + (0x12))) + 1;
        (*(u8 *)((s8 *)(arg1) + (0x12))) = temp_v0;
        if ((u32) temp_v0 >= 9U) {
            (*(u8 *)((s8 *)(arg1) + (0x11))) = 2U;
            (*(u8 *)((s8 *)(arg1) + (0x12))) = 8U;
        }
        break;
    case 2:
        temp_v0_2 = (*(u8 *)((s8 *)(arg1) + (0x12))) - 1;
        (*(u8 *)((s8 *)(arg1) + (0x12))) = temp_v0_2;
        if (!temp_v0_2) {
            (*(s8 *)((s8 *)(arg1) + (0x10))) = 0;
            (*(u8 *)((s8 *)(arg1) + (0x11))) = 0U;
            (*(u8 *)((s8 *)(arg1) + (0x12))) = 0U;
        }
        break;
    }
    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x1028;
    (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0xC))) = (s16) ((*(u8 *)((s8 *)(arg1) + (0x12))) << 9);
    return func_80066288(arg0, (s32) temp_a1);
}

s32 ovl30_801671cc(s32 arg0) {
    ovl30_D_80167d6a += arg0;
    if (ovl30_D_80167d6a > 8) {
        ovl30_D_80167d6a = 8;
        return 1;
    }
    if (ovl30_D_80167d6a < -8) {
        ovl30_D_80167d6a = -8;
        return -1;
    }
    return 0;
}

s32 ovl30_8016721c(s32 arg0) {
    s8 temp_v0;

    temp_v0 = (u8) ovl30_D_80167d6b + arg0;
    ovl30_D_80167d6b = temp_v0;
    if (temp_v0 >= 9) {
        ovl30_D_80167d6b = 8;
        return 1;
    }
    if (temp_v0 < -8) {
        ovl30_D_80167d6b = -8;
        return -1;
    }
    return 0;
}

void ovl30_8016726c(void *arg0, void *arg1) {
    u16 temp_v0;
    u16 temp_v0_2;
    u8 temp_v1;
    void *temp_a1;

    if ((*(u8 *)((s8 *)(arg1) + (0x15))) == 0) {
        temp_v1 = (*(u8 *)((s8 *)(arg1) + (0x14)));
        switch (temp_v1) {                          
        case 0:
            (*(u8 *)((s8 *)(arg1) + (0x14))) = 1U;
            (*(u16 *)((s8 *)(arg1) + (0x16))) = 0U;
            break;
        case 1:
            temp_v0 = (*(u16 *)((s8 *)(arg1) + (0x16))) + 0x200;
            (*(u16 *)((s8 *)(arg1) + (0x16))) = temp_v0;
            if ((s16) temp_v0 >= 0x2801) {
                (*(u16 *)((s8 *)(arg1) + (0x16))) = 0x2800U;
                (*(u8 *)((s8 *)(arg1) + (0x14))) = 2U;
            }
            break;
        case 2:
            temp_v0_2 = (*(u16 *)((s8 *)(arg1) + (0x16))) - 0x800;
            (*(u16 *)((s8 *)(arg1) + (0x16))) = temp_v0_2;
            if ((s16) temp_v0_2 < 0) {
                (*(u16 *)((s8 *)(arg1) + (0x16))) = 0U;
                (*(u8 *)((s8 *)(arg1) + (0x14))) = 1U;
            }
            break;
        }
        temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2F0;
        if ((s16) (*(u16 *)((s8 *)(arg1) + (0x16))) < 0x1000) {
            (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0x10))) = 0;
            (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0x14))) = (s16) (0x1000 - (*(u16 *)((s8 *)(arg1) + (0x16))));
        } else {
            (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0x10))) = (s16) ((*(u16 *)((s8 *)(arg1) + (0x16))) - 0x1000);
            (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0x14))) = 0;
        }
        func_80066288(arg0, temp_a1, arg0);
    }
}

void ovl30_80167374(void *arg0, s32 arg1, u8 arg2) {
    extern s32 func_80032d14();
    extern s32 func_80037780();
    extern S_800e1130 D_800e1130;
    extern Entry30 ovl30_D_80167ff4[];

    SVECTOR sv;
    s32 temp_a1;
    u32 temp_v1;
    u32 hi;
    u8 *temp_a0;
    Entry30 *temp_s2;

    temp_s2 = &ovl30_D_80167ff4[arg2];
    temp_a1 = (s16) func_80032d14((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))), D_800e1130.unk2A, D_800e1130.unk32);
    temp_a0 = *(u8 **)((s8 *)(arg0) + (0x234)) + ((arg1 & 0xFF) * 0x178);
    temp_v1 = temp_s2->b0;
    hi = temp_v1 & 0x7F;
    if (!(temp_v1 & 0x80)) {
        sv.vx = (*(s16 *)(temp_a0 + 0x4E));
        sv.vy = (*(s16 *)(temp_a0 + 0x52));
        sv.vz = (*(s16 *)(temp_a0 + 0x56));
        func_80037780((hi << 0x18) | ((temp_s2->b1 + temp_s2->h2) << 0x10) | temp_s2->h4, temp_a1, &D_800e9028, &sv);
    } else {
        sv.vz = 0;
        sv.vy = 0;
        sv.vx = 0x12C;
        func_80037780((hi << 0x18) | ((temp_s2->b1 + temp_s2->h2) << 0x10) | temp_s2->h4, temp_a1, temp_a0 + 0x38, &sv);
    }
}

void ovl30_8016747c(Work_u30 *arg0, u8 arg1, u8 arg2, SVECTOR *arg3) {
    extern s32 func_80032d14(s32, s32, s32, s32);
    extern void func_80037780(s32, s32, void *, SVECTOR *);
    extern Work_u30 D_800e1130;
    extern Entry6 ovl30_D_80167ff4[];

    SVECTOR sv;
    Entry6 *e;
    s32 ang;
    Part *p;
    u8 f0;
    s32 id;

    e = &ovl30_D_80167ff4[arg2];
    ang = (s16)func_80032d14(arg0->x, arg0->z, D_800e1130.x, D_800e1130.z);
    p = &arg0->parts[arg1];
    f0 = e->a;
    id = f0 & 0x7F;
    if (!(f0 & 0x80)) {
        sv.vx = p->f4E + arg3->vx;
        sv.vy = p->f52 + arg3->vy;
        sv.vz = p->f56 + arg3->vz;
        func_80037780((id << 24) | ((e->b + e->c) << 16) | e->d, ang, &D_800e9028, &sv);
    } else {
        func_80037780((id << 24) | ((e->b + e->c) << 16) | e->d, ang, p->f38, arg3);
    }
}

void ovl30_80167598(s32 arg0) {
    extern D_Struct D_800e1130;

    D_Struct *p = &D_800e1130;
    p->f4 = 2;
    p->f5 = (s8)(arg0 + 2);
    p->f6 = 0;
    p->f7 = 0;
}

void ovl30_801675bc(OtherS *arg0, s32 arg1, s32 arg2) {
    extern StructE1130 D_800e1130;

    s32 x;
    D_800e1130.f250 = arg0;
    x = arg0->f224;
    D_800e1130.f4 = 0x05000000;
    D_800e1130.f224 = x;
    D_800e1130.f228 = arg0->f228;
    ((u8 *)&D_800e1130)[5] = arg1 + arg2;
}

void ovl30_801675ec(void) {
    extern D_Struct D_800e1130;

    D_Struct *p = &D_800e1130;
    p->f4 = 3;
    p->f5 = 0;
    p->f6 = 0;
    p->f7 = 0;
}

s32 ovl30_8016760c(Work_u34 *arg0, s32 arg1) {
    extern Work_u34 D_800e1130;
    extern s16 ovl30_D_80167d6c[];

    Work_u34 *pl;
    Part_u34 *p;
    s32 idx;
    s32 dy;

    pl = &D_800e1130;
    idx = arg1 * 2;
    p = &arg0->parts[ovl30_D_80167d6c[idx]];
    if (!(pl->f26F & 0x80) && pl->f1F2 >= 0) {
        if (func_80033024(&pl->f28, &p->f4C, ovl30_D_80167d6c[idx + 1])) {
            dy = arg0->f2C - p->f50;
            if (dy < 0) {
                dy = -dy;
            }
            if (dy < 3300) {
                return 1;
            }
        }
    }
    return 0;
}
