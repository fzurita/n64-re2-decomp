/* Merged Pure-C TU: ovl35/ovl35_mod_02 (27 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 f00;
    u8 pad01[9];
    u8 f0A;
    s8 f0B;
    u8 pad0C[6];
    u8 f12;
    s8 f13;
} Sub2B4;
typedef struct {
    u8 pad00[5];
    u8 f05;
    union {
        u16 h;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } f06;
    u8 pad08[0x5C];
    s16 f64;
    u8 pad66[0x17A];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x96];
    s32 f28C;
    s32 f290;
    u8 pad294[0x20];
    Sub2B4 f2B4;
} Work;
typedef struct {
    u8 pad0[0x19D3C];
    void *unk_19D3C;
} GlobalC76B0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 f00;
    u8 pad01[0xA];
    s8 f0B;
    u8 pad0C[8];
    u8 f14;
} SubWork;
typedef struct {
    u8 pad00[0x28];
    s32 f28[3];
    u8 pad34[0x23B];
    u8 f26F;
} PlayerWork;
typedef struct {
    u8 pad00[5];
    s8 f05;
    union {
        u16 half;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } state;
    u8 pad08[0x5C];
    u16 f64;
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 pad1E6;
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x1C];
    u32 *f214;
    u8 pad218[0x48];
    s16 f260;
    s16 f262;
    u8 pad264[0xB];
    u8 f26F;
    u8 pad270[0x1C];
    s32 f28C;
    s32 f290;
    u8 pad294[0x20];
    SubWork sub;
} EnemyWork;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
} GState;
typedef struct Work_u12 {
    u8 pad0[0x5];
    s8 f05;
    union {
        s16 s;
        struct { u8 b0, b1; } b;
    } f06;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x144];
    s32 f1AC;
    u8 pad1B0[0x32];
    s16 f1E2;
    u8 pad1E4[0x10];
    s16 f1F4;
    u8 pad1F6[0x11];
    s8 f207;
    u8 pad208[0x56];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x44];
    u8 f2B4;
    u8 pad2B5[0xF];
    u8 f2C4;
    u8 pad2C5[0x1];
    u8 f2C6;
    u8 f2C7;
    u8 pad2C8[0x10];
    s16 f2D8;
} Work_u12;
typedef struct {
    u8 pad0[0x19D3C];
    Work_u12 *f19D3C;
} GState_u12;
typedef struct {
    u8 pad[0x19C72];
    s16 f19C72;
} S_800c76b0;
typedef struct {
    u8 pad[0x19A3C];
    u32 f19A3C;
} S_800c76b0_u17;
typedef struct {
    u8 f00;
    u8 pad01[0x0F];
    u8 f10;
    u8 pad11;
    u8 f12;
    u8 f13;
    u8 pad14[0x0A];
    s16 f1E;
    s16 f20;
} Sub;
typedef struct {
    u8 pad00[5];
    u8 f05;
    u8 pad06[0x22];
    s32 f28;
    s32 pad2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    union {
        u32 w;
        u8 b[4];
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0xBE];
    Sub sub;
    u8 f2D6;
    u8 f2D7;
} Work_u20;
typedef struct {
    u8 pad00[0x19D3C];
    Work_u20 *f19D3C;
} GState_u20;
typedef struct M2cAutoStruct_ovl35_80164a38_arg0 {
    u8 pad_0[0x5];
    u8 f_0x5;
    s16 f_0x6;
    u8 pad_1[0x22C];
    u8 *f_0x234;
    u8 pad_2[0x37];
    u8 f_0x26F;
    u8 pad_3[0x4C];
    u8 f_0x2BC;
    u8 f_0x2BD;
    u8 pad_4[0x7];
    u8 f_0x2C5;
    u8 pad_5[0x5];
    s8 f_0x2CB;
    u8 pad_6[0xA];
    u8 f_0x2D6;
} M2cAutoStruct_ovl35_80164a38_arg0;
typedef struct {
    s32 f0;
    u8 pad4[0x50];
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
} Sub60;
typedef struct {
    u32 f0;
    u8 pad4[0x5C];
    Sub60 f60;
    u8 padC4[0x60];
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[0x4E];
} Part;
typedef struct {
    u8 pad0[6];
    s8 f6;
    s8 f7;
    u8 pad8[1];
    u8 f9;
    u8 padA[2];
    u8 fC;
    u8 fD;
    u8 fE;
    u8 padF[8];
    s8 f17;
    s8 f18;
} Sub2B4_u26;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x24];
    s32 f2C;
    u8 pad30[0x1B8];
    s32 f1E8;
    u8 pad1EC[0x48];
    Part *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x44];
    Sub2B4_u26 f2B4;
} Work_u26;

extern u16 ovl35_D_801666e4[];
extern s32 ovl35_D_80166704;
extern u8 ovl35_D_80166710[];
extern s32 ovl35_D_80166718;
extern void (*ovl35_D_80166724[])(void *, s32, s32);
extern s32 ovl35_D_80166734[];
extern void (*ovl35_D_80166670[])(void *, s32, s32);
extern u8 ovl35_D_80166780[];
extern u8 ovl35_D_80166794[];
extern s32 ovl35_D_801667a8;
extern void (*ovl35_D_801667b8[])(void *, s32, s32);
extern s32 ovl35_D_801667c8[];

extern s32 func_80032d14();
extern s32 ovl35_801665a0();
extern void ovl35_80162564();
extern s32 ovl35_801664b0();
extern void func_800653d0(EnemyWork *, void *, s32, s32);
extern s8 ovl35_80166074(Work_u12 *);
extern s32 ovl35_80166270();
extern s32 ovl35_801663a4();
extern void func_80032dbc(Work_u20 *, s32, s32, s32);
extern s32 ovl35_801625e0();
void ovl35_80164544(void *arg0);
void ovl35_801647ac(Work_u20 *arg0, s32 arg1, s32 arg2);

void ovl35_80163138(Work *arg0, s32 arg1, s32 arg2) {
    extern void func_80033648(Work *);
    extern void func_80089d54(Work *, s32, s32, s32);
    extern void ovl35_801623ac(Work *);
    extern void ovl35_8016304c(Work *, s32, s32);

    s32 dist;
    Sub2B4 *sub = &arg0->f2B4;
    s16 uninit;

    if (arg0->f2B4.f00 != 0) {
        dist = arg0->f290 & 0x3FFFFFFF;
    } else {
        dist = arg0->f28C;
    }
    if (arg0->f06.b.f06 == 0) {
        arg0->f06.b.f06 = 1;
        arg0->f1E8 = 0x02000F00;
        arg0->f1E0 = 0x32;
        arg0->f1F4 = (dist >> 1) / 50;
        sub->f0B = 0x10;
        arg0->f1E4 = 0;
        arg0->f1E2 = 0;
        arg0->f64 = 0;
    }
    ovl35_8016304c(arg0, arg1, arg2);
    if (--arg0->f1F4 == 0 || uninit == 0) {
        arg0->f05 = 0xB;
        switch (sub->f0A) {
        case 0:
            if (dist > 10000) {
                arg0->f05 = 1;
            }
            break;
        case 1:
            if (dist > 6000) {
                arg0->f05 = 1;
            } else {
                sub->f13 = 0;
                sub->f12 = 1;
            }
            break;
        }
        sub->f0A++;
        arg0->f06.h = 0;
    }
    ovl35_801623ac(arg0);
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80033648(arg0);
}

void ovl35_801632bc(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();
    extern GlobalC76B0 D_800c76b0;
    extern s32 D_800e1130;

    void *a3;
    s32 v0;
    s32 diff;
    s8 step;
    u8 idx;

    if (*(u8 *)((s8 *)arg0 + 0x2B4) != 0) {
        a3 = D_800c76b0.unk_19D3C;
    } else {
        a3 = &D_800e1130;
    }
    if (*(u8 *)((s8 *)arg0 + 6) == 0) {
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(u16 *)((s8 *)arg0 + 0x66) &= 0xFFF;
        v0 = func_80032d14(
            *(s16 *)((s8 *)arg0 + 0x2A),
            *(s16 *)((s8 *)arg0 + 0x32),
            *(s16 *)((s8 *)a3 + 0x2A),
            *(s16 *)((s8 *)a3 + 0x32)) + 0x800;
        *(s16 *)((s8 *)arg0 + 0x1F4) = (v0 & 0xC00) + ((v0 & 0x200) * 2);
        diff = *(s16 *)((s8 *)arg0 + 0x66) - *(s16 *)((s8 *)arg0 + 0x1F4);
        if (diff < 0) {
            diff = -diff;
        }
        *(s16 *)((s8 *)arg0 + 0x1F6) = diff;
        step = -0x30;
        if (*(s16 *)((s8 *)arg0 + 0x66) < *(s16 *)((s8 *)arg0 + 0x1F4)) {
            step = 0x30;
        }
        *(s8 *)((s8 *)arg0 + 0x206) = step;
        if (*(u16 *)((s8 *)arg0 + 0x1F6) & 0x800) {
            *(s16 *)((s8 *)arg0 + 0x1F6) = 0xFFF - *(u16 *)((s8 *)arg0 + 0x1F6);
            *(s8 *)((s8 *)arg0 + 0x206) = -*(s8 *)((s8 *)arg0 + 0x206);
        }
        *(u8 *)((s8 *)arg0 + 0x207) = 0;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x03000F00;
    }
    *(u16 *)((s8 *)arg0 + 0x66) += *(s8 *)((s8 *)arg0 + 0x206);
    idx = (*(u8 *)((s8 *)arg0 + 0x207))++;
    *(u16 *)((s8 *)arg0 + 0x64) = ovl35_D_801666e4[idx & 7];
    if ((*(s16 *)((s8 *)arg0 + 0x1F6) -= 0x30) <= 0) {
        *(s8 *)((s8 *)arg0 + 0x2C4) = 1;
        *(s8 *)((s8 *)arg0 + 5) = 0xB;
        *(s16 *)((s8 *)arg0 + 6) = 0;
        *(s8 *)((s8 *)arg0 + 0x2BE) = 1;
        *(s16 *)((s8 *)arg0 + 0x66) = *(s16 *)((s8 *)arg0 + 0x1F4);
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
}

void ovl35_8016345c(void *arg0) {
    ((s32 (*)()) (&ovl35_D_80166704)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

s32 ovl35_80163490(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80089d54();

    s32 var_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000F00;
        ovl35_801665a0(arg0, 1);
        (*(s8 *)((s8 *)(arg0) + (0x2C5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    }
    var_v0 = func_80089d54(arg0, arg1, arg2, 0x100);
    if (var_v0 != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 4);
        ovl35_801665a0(arg0, 1);
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x30F;
        func_80032b5c(arg0, 0);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08000000;
        (*(u16 *)((s8 *)(arg0) + (0x68))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x68))) - 0x400);
        var_v0 = func_80089d54(arg0, arg1, arg2, 0x100);
    }
    return var_v0;
}

void ovl35_80163570(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 func_80089d54();

    u16 temp_v0_2;
    s32 r;
    u8 t;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        r = func_80033604();
        t = ovl35_D_80166710[r & 7];
        (*(u8 *)((s8 *)(arg0) + (0x2C3))) = 0U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((s8) t + 0x96);
    }
    temp_v0_2 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_2;
    if (((temp_v0_2 << 0x10) == 0) || ((*(u8 *)((s8 *)(arg0) + (0x2C3))) != 0)) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
}

void ovl35_80163620(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032bd8();
    extern s32 func_80033604();
    extern s32 func_80033648();
    extern s32 func_80077d18();
    extern s32 func_80089d54();

    u16 temp_s0;

    if (*(u8 *)(arg0 + 7) == 0) {
        *(u8 *)(arg0 + 7) = 1;
        *(s16 *)(arg0 + 0x1E0) = -0x46;
        *(s16 *)(arg0 + 0x1E2) = 0;
        *(u16 *)(arg0 + 0x1F4) = *(u16 *)(arg0 + 0x66);
        *(s8 *)(arg0 + 0x206) = (func_80033604() & 1) ? 0x40 : -0x40;
        *(s32 *)(arg0 + 0x1E8) = 0x04000F00;
    }
    if (*(s16 *)(arg0 + 0x68) < 0) {
        *(s16 *)(arg0 + 0x68) += 0x80;
    } else {
        *(s16 *)(arg0 + 0x68) = 0;
        *(s8 *)(arg0 + 0x2C5) = 0;
    }
    *(u16 *)(arg0 + 0x66) += (s8)(*(u8 *)(arg0 + 0x206));
    if (*(s16 *)(arg0 + 0x1E2) < 0x1F4) {
        *(s16 *)(arg0 + 0x1E2) += 0xA;
    }
    temp_s0 = *(u16 *)(arg0 + 0x68);
    *(s16 *)(arg0 + 0x68) = 0;
    func_80032bd8(arg0, *(s16 *)(arg0 + 0x1F4) - *(s16 *)(arg0 + 0x66), 0);
    *(s16 *)(arg0 + 0x68) = temp_s0;
    if ((*(s32 *)(arg0 + 0x2C) + 0x30F) >= *(s16 *)(arg0 + 0x25E)) {
        *(s32 *)(arg0 + 0x2C) = *(s16 *)(arg0 + 0x25E) - 0x30F;
        *(s8 *)(arg0 + 0x2BC) = 0;
        func_80077d18(7, arg0);
        if (*(s16 *)(arg0 + 0x68) >= 0) {
            if (*(u8 *)(arg0 + 4) == 1) {
                *(s8 *)(arg0 + 5) = 0;
                *(s16 *)(arg0 + 6) = 0;
            } else {
                *(s16 *)(arg0 + 6) = 0x200;
            }
            *(s32 *)arg0 &= ~4;
            ovl35_801665a0(arg0, 0);
            *(s8 *)(arg0 + 0x2C4) = 0;
            *(s8 *)(arg0 + 0x2C3) = 0;
            *(s32 *)(arg0 + 0x1E8) = 0xF00;
            *(s32 *)(arg0 + 0x2C) = *(s16 *)(arg0 + 0x25E);
        }
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80033648(arg0);
}

void ovl35_801637c0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);
    extern s32 func_80077d18();
    extern s32 func_80089d54();

    SVECTOR sv1;
    SVECTOR sv2;
    s32 pad[8];

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s16 *)((s8 *)arg0 + 0x1F6) = 6;
        *(s8 *)((s8 *)arg0 + 0x206) = 0xF;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x1E2) = 0;
        *(s8 *)((s8 *)arg0 + 0x2BC) = 1;
        *(s8 *)((s8 *)arg0 + 0x207) = -8;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x04000F00;
        *(s16 *)((s8 *)arg0 + 0x64) = 0;
        ovl35_80162564(arg0);
    case 1:
        if (*(u8 *)((s8 *)arg0 + 7) == 0) {
            *(s32 *)((s8 *)arg0 + 0x2C) -= 0x6F;
            if (*(s32 *)((s8 *)arg0 + 0x2C) <= *(s16 *)((s8 *)arg0 + 0x25E) - 0x30F) {
                *(u8 *)((s8 *)arg0 + 7) = 1;
            }
        } else {
            *(s32 *)((s8 *)arg0 + 0x2C) += *(s8 *)((s8 *)arg0 + 0x207);
            if (*(s8 *)((s8 *)arg0 + 0x206) == 0xF || *(s8 *)((s8 *)arg0 + 0x206) == 7) {
                func_80077d18(5, arg0);
            }
            if (--(*(s8 *)((s8 *)arg0 + 0x206)) == 0) {
                *(s8 *)((s8 *)arg0 + 0x206) = 0xF;
                {
                    s32 neg = *(s8 *)((s8 *)arg0 + 0x207);
                    *(s8 *)((s8 *)arg0 + 0x207) = -neg;
                }
                if (--(*(s16 *)((s8 *)arg0 + 0x1F6)) == 0) {
                    *(u8 *)((s8 *)arg0 + 6) = 2;
                    *(s32 *)((s8 *)arg0 + 0x1E8) = 0xF00;
                }
            }
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (*(s16 *)((s8 *)arg0 + 0x1F6) < 6) {
            sv1.vx = *(s16 *)((s8 *)arg0 + 0x2A);
            sv1.vy = *(s16 *)((s8 *)arg0 + 0x2E);
            sv1.vz = *(s16 *)((s8 *)arg0 + 0x32);
            sv2.vx = 0x400 - ((func_80033604() & 0xFF) * 0x10);
            {
                s32 off = ((func_80033604() & 0x1F) * 8) + 0x32;
                sv2.vy = *(s16 *)((s8 *)arg0 + 0x25E) - off;
            }
            sv2.vz = ((func_80033604() & 0xFF) * 0x10) - 0x600;
            ovl35_801664b0(arg0, 5, &sv1, &sv2);
        }
        break;
    case 2:
        if (*(s32 *)((s8 *)arg0 + 0x2C) < *(s16 *)((s8 *)arg0 + 0x25E)) {
            *(s32 *)((s8 *)arg0 + 0x2C) += 0x6F;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(s8 *)((s8 *)arg0 + 0x2BC) = 0;
            *(s8 *)((s8 *)arg0 + 5) = 1;
            *(s16 *)((s8 *)arg0 + 6) = 0;
            *(s32 *)((s8 *)arg0 + 0x2C) = *(s16 *)((s8 *)arg0 + 0x25E);
        }
        break;
    }
}

void ovl35_80163a10(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(EnemyWork *, s32);
    extern s32 func_80032e74(EnemyWork *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern void func_80033648(EnemyWork *);
    extern void func_80089d54(EnemyWork *, s32, s32, s32);
    extern s32 ovl35_80165fb4(EnemyWork *, s32, s32, s32);
    extern GState D_800c76b0;
    extern PlayerWork D_800e1130;

    SubWork *sub;
    PlayerWork *pl;
    s32 dist;
    s32 turn;

    sub = &arg0->sub;
    pl = &D_800e1130;
    if (sub->f00 != 0) {
        dist = arg0->f290 & 0x3FFFFFFF;
    } else {
        dist = arg0->f28C;
    }
    turn = func_80032e74(arg0, arg0->f260, arg0->f262, sub->f0B);
    switch (arg0->state.b.f06) {
        case 0:
            arg0->f1E8 = 0x03000F00;
            arg0->state.b.f06 = 1;
            arg0->f1E0 = 75;
            arg0->f1F4 = dist / 75;
            arg0->f1F6 = (func_80033604() & 0xF) + 31;
            sub->f0B = 24;
            arg0->f1E4 = 0;
            arg0->f1E2 = 0;
            arg0->f64 = 0;
        case 1:
            func_800653d0(arg0, pl->f28, 0, 0);
            arg0->f66 += turn;
            arg0->f64 = ovl35_D_801666e4[(arg0->f1F4 >> 1) & 7];
            arg0->f1E0 = 75;
            if (!(*arg0->f214 & 0x10000)) {
                arg0->f1E0 = 37;
            }
            func_80032b5c(arg0, 0);
            if (--arg0->f1F6 == 0) {
                arg0->state.half = 0x200;
                arg0->f1F6 = (func_80033604() & 0x1F) + 15;
                arg0->f64 = 0;
                arg0->f1E8 = 0xF00;
            }
            if (--arg0->f1F4 == 0) {
                arg0->f05 = 4;
                arg0->state.half = 0;
            }
            break;
        case 2:
            if (--arg0->f1F6 == 0 || dist < 3000) {
                arg0->state.half = 0x100;
                arg0->f1F6 = (func_80033604() & 0x1F) + 15;
                arg0->f1E8 = 0x03000F00;
            }
            break;
    }
    if (sub->f14 == 0 && !(D_800c76b0.f19A78 & 0x20)) {
        if (ovl35_80165fb4(arg0, 0, 0x73A, 0x180) != 0) {
            arg0->f26F |= 0x80;
            pl->f26F |= 0x80;
            arg0->f05 = 3;
            arg0->state.half = 0;
            D_800c76b0.f19A78 |= 0x20;
        }
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80033648(arg0);
}

void ovl35_80163cdc(void *arg0) {
    ((s32 (*)()) (&ovl35_D_80166718)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

s32 ovl35_80163d10(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80089d54();

    (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 4);
    ovl35_801665a0(arg0, 1);
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x30F;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    func_80032b5c(arg0, 0);
    (*(s16 *)((s8 *)(arg0) + (0x68))) = -0x400;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08000000;
    return func_80089d54(arg0, arg1, arg2, 0x100);
}

s32 ovl35_80163da4(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x2C3))) = 0U;
    }
    if (((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) || ((*(u8 *)((s8 *)(arg0) + (0x2C3))) != 0)) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
    }
    return func_80089d54(arg0, arg1, arg2, 0x100);
}

void ovl35_80163df0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033648();
    extern s32 func_80089d54();

    ovl35_D_80166724[*(u8 *)((s8 *)(arg0) + 6)](arg0, arg1, arg2);
    func_80089d54(arg0, arg1, arg2, 0x200);
    func_80033648(arg0);
}

void ovl35_80163e60(Work_u12 *arg0) {
    extern void func_80032bd8(Work_u12 *, s32, s32);
    extern s16 func_80032e74(Work_u12 *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern s32 ovl35_80165fb4(Work_u12 *, s32, s32, s32);
    extern GState_u12 D_800c76b0;
    extern Work_u12 D_800e1130;

    Work_u12 *target;
    s32 vy;

    if (arg0->f2B4 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    if (arg0->f207 == 0 && arg0->f2C7 != 0) {
        arg0->f66 += func_80032e74(arg0, target->f28, target->f30, 4);
        arg0->f207 = ovl35_80166074(arg0);
        if (arg0->f207 != 0) {
            arg0->f66 += (func_80033604() & 1) ? 0x80 : -0x80;
        }
    }
    arg0->f1E2 += arg0->f1F4;
    func_80032bd8(arg0, 0, 0);
    switch (arg0->f06.b.b1) {
    case 0:
        if (arg0->f1E2 >= 0) {
            arg0->f06.b.b1 = 1;
            arg0->f2D8 = (arg0->f2C - arg0->f25E) >> 1;
        }
        break;
    case 1:
        if (arg0->f2C >= arg0->f2D8) {
            arg0->f06.b.b1 = 2;
            arg0->f1F4 = -arg0->f1F4;
        }
        break;
    case 2:
        if (arg0->f2C + 0xC3 >= arg0->f25E) {
            arg0->f06.s = 0x200;
            return;
        }
        if (arg0->f1E2 <= arg0->f1F4) {
            arg0->f06.b.b1 = 3;
            {
                s32 v = arg0->f1F4;
                if (v < 0) {
                    v = -v;
                }
                arg0->f1E2 = v;
            }
            arg0->f1F4 = 0;
        }
        break;
    case 3:
        if (arg0->f2C + 0xC3 >= arg0->f25E) {
            arg0->f06.s = 0x200;
            return;
        }
        break;
    }
    vy = arg0->f1E2;
    if (vy < 0) {
        vy = -vy;
    }
    if (vy < arg0->f1F4 * 2 && arg0->f06.b.b1 < 2) {
        if (arg0->f2C4 != 0 && (arg0->f1AC & 1)) {
            arg0->f05 = 7;
            arg0->f06.s = 0;
        }
        if (arg0->f2C6 != 0 && ovl35_80165fb4(arg0, 0, 0x73A, 0x180) != 0) {
            arg0->f26F |= 0x80;
            target->f26F |= 0x80;
            arg0->f05 = 3;
            arg0->f06.s = 0;
        }
    }
}

void ovl35_801640e0(void *arg0) {
    extern s32 func_80032b5c();
    extern s32 func_80033604();
    extern s32 func_80033648();
    extern s32 ovl35_801623ac();
    extern S_800c76b0 D_800c76b0;

    s32 var_a2;
    s32 dx;
    s32 dz;

    switch (*(u8 *)((u8 *)arg0 + 7)) {
    case 0:
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(u16 *)((u8 *)arg0 + 0x1F4) = 0xF;
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x03000700;
        var_a2 = 0;
        dx = *(s32 *)((u8 *)arg0 + 0x28) - *(s16 *)((u8 *)arg0 + 0x2DA);
        *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
        if (dx < 0) {
            dx = -dx;
        }
        if (dx < 0x320) {
            dz = *(s32 *)((u8 *)arg0 + 0x30) - *(s16 *)((u8 *)arg0 + 0x2DC);
            if (dz < 0) {
                dz = -dz;
            }
            if (dz < 0x320) {
                var_a2 = 1;
            }
        }
        if (var_a2 == 0) {
            *(u8 *)((u8 *)arg0 + 0x2DE) = 0;
        } else {
            if (++(*(u8 *)((u8 *)arg0 + 0x2DE)) >= 3) {
                *(s32 *)((u8 *)arg0 + 4) = 0x010C0000;
                return;
            }
        }
    case 1:
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0x4B;
        if (!(**(s32 **)((u8 *)arg0 + 0x214) & 0x10000)) {
            *(s16 *)((u8 *)arg0 + 0x1E0) = 0x25;
        }
        func_80032b5c(arg0, 0);
        if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == 0 || (*(s32 *)((u8 *)arg0 + 0x1AC) & 1)) {
            *(u8 *)((u8 *)arg0 + 7) = 2;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x700;
            *(u16 *)((u8 *)arg0 + 0x1F4) = (func_80033604() & 0xF) + 0xF;
        }
        func_80033648(arg0);
        break;
    case 2:
        if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            if (D_800c76b0.f19C72 < 0) {
                *(s32 *)((u8 *)arg0 + 4) = 0x01090000;
            }
        }
        break;
    }
    ovl35_801623ac(arg0);
}

void ovl35_8016428c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033648();
    extern s32 func_80089d54();
    extern s32 ovl35_801623ac();
    extern s32 ovl35_8016304c();

    s32 var_s1;
    u16 temp_v0;
    void *temp_a0;

    temp_a0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (0x2B4))) != 0) {
        var_s1 = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        var_s1 = (*(s32 *)((s8 *)(arg0) + (0x28C)));
    }
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x32;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x1C2U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
        (*(s8 *)((s8 *)(temp_a0) + (0xB))) = 0x10;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
        (*(s8 *)((s8 *)(temp_a0) + (0x2A))) = 0;
    }
    ovl35_8016304c(arg0, arg1, arg2);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if (((temp_v0 << 0x10) == 0) || (var_s1 < 0x6A4)) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(u16 *)((s8 *)(arg0) + (6))) = 0;
    }
    ovl35_801623ac(arg0);
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80033648(arg0);
}

void ovl35_80164398(void *arg0) {
    (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    ((s32 (*)()) (ovl35_D_80166734)[(*(u8 *)((s8 *)(arg0) + (5))) - 1])();
}

void ovl35_801643d4(void *arg0, s32 arg1, s32 arg2) {
    extern f32 func_80077d18();

    u8 val;
    u8 *p = (u8 *)arg0 + 0x2B4;

    val = ovl35_D_80166794[*(u8 *)((u8 *)arg0 + 5) - 1];
    if (val != 0 && p[0x11] == 0) {
        ovl35_801663a4(arg0, ovl35_D_80166780[*(u8 *)((u8 *)arg0 + 5) - 1], val);
    } else {
        ovl35_80166270(arg0, 0, ovl35_D_80166780[*(u8 *)((u8 *)arg0 + 5) - 1]);
    }
    if (p[0x23] == 0) {
        func_80077d18(3, arg0);
    }
    p[0x23] = 0;
    ovl35_80164544(arg0);
    *(u8 *)((u8 *)arg0 + 0x2D6) = *(u8 *)((u8 *)arg0 + 5);
    *(s32 *)((u8 *)arg0 + 4) = (p[0xC] << 0x10) + (p[0xD] << 8) + p[0xE] + 0x01000000;
    *(u16 *)((u8 *)arg0 + 0x1E0) = *(u16 *)(p + 0x1C);
    *(u16 *)((u8 *)arg0 + 0x1E2) = *(u16 *)(p + 0x1E);
    *(u16 *)((u8 *)arg0 + 0x1E4) = *(u16 *)(p + 0x20);
    ovl35_D_80166670[*(u8 *)((u8 *)arg0 + 5)](arg0, arg1, arg2);
    p[0xC] = *(u8 *)((u8 *)arg0 + 5);
    p[0xD] = *(u8 *)((u8 *)arg0 + 6);
    p[0xE] = *(u8 *)((u8 *)arg0 + 7);
    *(u16 *)(p + 0x1C) = *(u16 *)((u8 *)arg0 + 0x1E0);
    *(u16 *)(p + 0x1E) = *(u16 *)((u8 *)arg0 + 0x1E2);
    *(u16 *)(p + 0x20) = *(u16 *)((u8 *)arg0 + 0x1E4);
}

void ovl35_80164544(void *arg0) {
    extern S_800c76b0_u17 D_800c76b0;

    u32 var_v1;
    u8 *p;

    p = (u8 *)arg0 + 0x2B4;
    if (p[0x11] != 0) {
        p[0xF] = 1U;
    }
    var_v1 = 0xFA;
    if (D_800c76b0.f19A3C & 0x20) {
        var_v1 = 0xC8;
    }
    if ((p[0x15] != 0) && (p[0xF] == 0) && (p[9] & 1) && ((u32)(*(s16 *)((s8 *)(arg0) + (0x1F2))) < ((p[0x15] * var_v1) / 3U))) {
        p[0xF] = 1U;
        p[0x15]--;
    }
}

void ovl35_801645f0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    ((s32 (*)()) (&ovl35_D_801667a8)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    if ((*(u8 *)((s8 *)(arg0) + (6))) != 0) {
        func_80089d54(arg0, arg1, arg2, 0x100);
    }
    (*(u16 *)((s8 *)(temp_s1) + (0x1C))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E0)));
    (*(u16 *)((s8 *)(temp_s1) + (0x1E))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E2)));
    (*(u16 *)((s8 *)(temp_s1) + (0x20))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E4)));
}

void ovl35_80164684(void *arg0, s32 arg1, s32 arg2) {
    extern f32 func_80077d18();
    extern s32 func_80089d54();

    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    func_80077d18(3, arg0);
    (*(s8 *)((s8 *)(temp_s1) + (0x2A))) = 0;
    if ((*(u8 *)((s8 *)(arg0) + (0x2BC))) == 0) {
        (*(s8 *)((s8 *)(arg0) + (0x2BA))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000000;
        (*(u8 *)((s8 *)(arg0) + (0x2BD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2BD))) | 0x80);
        func_80089d54(arg0, arg1, arg2, 0x100);
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(s8 *)((s8 *)(temp_s1) + (0x2B))) = 1;
        (*(s8 *)((s8 *)(temp_s1) + (0x14))) = 0;
        (*(u8 *)((s8 *)(temp_s1) + (0xC))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
        (*(u8 *)((s8 *)(temp_s1) + (0xD))) = (u8) (*(u8 *)((s8 *)(arg0) + (6)));
        (*(u8 *)((s8 *)(temp_s1) + (0xE))) = (u8) (*(u8 *)((s8 *)(arg0) + (7)));
        return;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2C5))) != 0) {
        ovl35_801643d4(arg0, arg1, arg2);
        return;
    }
    (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    if ((*(u8 *)((s8 *)(arg0) + (0x2D7))) == 0) {
        func_80077d18(3, arg0);
    }
    (*(u8 *)((s8 *)(arg0) + (0x2D7))) = 0U;
    ovl35_80166270(arg0, 0, ovl35_D_80166780[(*(u8 *)((s8 *)(arg0) + (5))) - 1]);
    ovl35_801647ac(arg0, arg1, arg2);
}

void ovl35_801647ac(Work_u20 *arg0, s32 arg1, s32 arg2) {
    extern void func_80089d54(Work_u20 *, s32, s32, s32);
    extern GState_u20 D_800c76b0;
    extern Work_u20 D_800e1130;

    Work_u20 *target;
    Sub *s;

    if (arg0->sub.f00 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    s = &arg0->sub;
    arg0->f1E0 = 0;
    arg0->f1E2 = s->f1E;
    arg0->f1E4 = s->f20;
    if (arg0->f1E2 < 0) {
        arg0->f1E2 = 40;
    }
    arg0->f1F4 = 40;
    func_80032dbc(arg0, target->f28, target->f30, -0x100);
    s->f13 = 0;
    s->f12 = 0;
    s->f10 = 0;
    ovl35_80164544(arg0);
    arg0->f2D6 = arg0->f05;
    if (arg0->f1E8.b[0] != 4) {
        arg0->f1E8.w = 0x04000F00;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    arg0->f2D7 = 0;
}

void ovl35_801648ac(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();

    ovl35_80166270(arg0, (func_80033604() + 1) & 1, 0);
    ovl35_801643d4(arg0, arg1, arg2);
}

void ovl35_8016490c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl35_80166270(arg0, 0, 7);
        ovl35_80164684(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&ovl35_D_801667a8)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    func_80089d54(arg0, arg1, arg2, 0x100);
}

void ovl35_801649ac(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    ovl35_D_801667b8[(*(u8 *)((s8 *)(arg0) + (6)))](arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (6))) != 3) {
        func_80089d54(arg0, arg1, arg2, 0x100);
    }
    (*(u16 *)((s8 *)(arg0) + (0x2D0))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E0)));
    (*(u16 *)((s8 *)(arg0) + (0x2D2))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E2)));
    (*(u16 *)((s8 *)(arg0) + (0x2D4))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E4)));
}

void ovl35_80164a38(M2cAutoStruct_ovl35_80164a38_arg0 *arg0, s32 arg1, s32 arg2) {
    extern f32 func_80077d18();

    u32 var_a2;
    s32 off;

    func_80077d18(3, arg0);
    arg0->f_0x2D6 = arg0->f_0x5;
    if (!(arg0->f_0x2BD & 1)) {
        arg0->f_0x5 = 7U;
        ovl35_80166270(arg0, 0, 3);
        return;
    }
    arg0->f_0x26F |= 0x80;
    arg0->f_0x2CB -= 0xF;
    if (arg0->f_0x2CB < 0) {
        arg0->f_0x2CB = 0;
    }
    if (arg0->f_0x2CB == 0) {
        for (var_a2 = 3; var_a2 < 7U; var_a2++) {
            u8 *p = arg0->f_0x234 + 0x60;
            (*(s32 *)(p + (var_a2 * 0x178))) = ovl35_D_801667c8[(s8)(arg0->f_0x2CB / 10)];
        }
    }
    if (arg0->f_0x2BC == 0) {
        arg0->f_0x6 = 0x200;
        return;
    }
    if (arg0->f_0x2C5 != 0) {
        arg0->f_0x6 = 0x300;
        return;
    }
    arg0->f_0x6 = 0x100;
    ovl35_801647ac(arg0, arg1, arg2);
}

void ovl35_80164b80(s32 arg0) {
    extern s32 func_80033604();

    ovl35_801625e0();
    ovl35_801663a4(arg0, 3, func_80033604() & 7);
}

void ovl35_80164bbc(Work_u26 *arg0) {
    Sub2B4_u26 *t0 = &arg0->f2B4;
    u32 i;
    Part *p;

    switch (*((u8 *)arg0 + 7)) {
    case 0:
        *((u8 *)arg0 + 7) = 1;
        arg0->f1E8 = 0;
        arg0->f2C = arg0->f25E;
        t0->f6 = 1;
        t0->f7 = 0;
        t0->f9 |= 0x80;
        if (t0->f17 == 0) {
            for (i = 3; i < 7; i++) {
                p = &arg0->f234[i];
                p->f128 = 0xFFF;
                p->f126 = 0xFFF;
                p->f124 = 0xFFF;
                p->f0 |= 0x400;
            }
            t0->f18 = 0x20;
        }
    case 1:
        for (i = 3; i < 7; i++) {
            p = &arg0->f234[i];
            p->f124 -= 0x80;
            p->f126 -= 0x80;
            p->f128 -= 0x80;
        }
        if (p->f124 <= 0x400) {
            *((u8 *)arg0 + 7) = 2;
        }
        break;
    case 2:
        if (arg0->f2B4.f17 == 0) {
            Part *src = &arg0->f234[13];
            Part *dst = &arg0->f234[3];
            for (i = 0; i < 4; i++, src++, dst++) {
                dst->f0 &= ~0x400;
                dst->f60.f54 = src->f60.f54;
                dst->f60.f5C = src->f60.f5C;
                dst->f60.f58 = src->f60.f58;
                dst->f60.f60 = src->f60.f60;
                dst->f60.f0 = src->f60.f0;
            }
            arg0->f2B4.f9 = 0;
        } else {
            arg0->f2B4.f18 = 0x10;
        }
        arg0->f4 = 0x01010000;
        arg0->f2B4.f9 &= 0x7F;
        arg0->f26F &= 0x7F;
        t0->fC = *((u8 *)arg0 + 5);
        t0->fD = *((u8 *)arg0 + 6);
        t0->fE = *((u8 *)arg0 + 7);
        break;
    }
}
