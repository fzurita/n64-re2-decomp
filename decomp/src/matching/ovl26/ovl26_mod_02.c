/* Merged Pure-C TU: ovl26/ovl26_mod_02 (13 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x19A78];
    u16 f19A78;
} S_800c76b0;
typedef struct {
    u8 pad0[2];
    s8 f2;
} SubWork;
typedef struct {
    u32 f0;
    u8 pad4[3];
    u8 f7;
    u8 pad8[0x128];
    u16 f130;
    u8 pad132[0xAE];
    u16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[0x70];
    u8 f25C;
    u8 pad25D[0x57];
    SubWork sub;
    u8 pad2B7[0x16];
    u8 f2CD;
} Work;
typedef struct {
    u8 pad[0x19D3C];
    s32 *unk19D3C;
} S_800c76b0_u1;
typedef struct {
    u8 pad[0x19A78];
    u16 unk19A78;
} S_800c76b0_u2;
typedef struct {
    u8 pad0[5];
    s8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x18C];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xBC];
    u8 f2B4;
} Work_u3;
typedef struct {
    u8 pad0[0x19D3C];
    Work_u3 *f19D3C;
} GlobalC76B0;
typedef struct {
    u8 pad[0x19A78];
    u16 unk19A78;
} S_800c76b0_u5;
typedef struct {
    u8 pad0[6];
    u16 f6;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0xFC];
    u16 f130;
    u8 pad132[0xAE];
    u16 f1E0;
    u8 pad1E2[0x24];
    s8 f206;
    u8 pad207[0xD];
    u32 *f214;
    u8 pad218[0x9C];
    u8 f2B4;
    u8 pad2B5[0x21];
    u8 f2D6;
    u8 f2D7;
} Work_u6;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u8 pad19A7A[0x2C2];
    Work_u6 *f19D3C;
} GlobalC76B0_u6;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u12;

extern u8 ovl26_D_80167298[];
extern s32 ovl26_D_801672a0;
extern s32 ovl26_D_801672ac;

extern s32 ovl26_80166a04();
extern void ovl26_80162948(void *);
extern s32 ovl26_80162678();
extern void func_80032e74(void *, s32, s32, s32);
extern void func_80033648(void *);
extern s32 ovl26_80166d14(void *, s32, s32);
extern void func_80037780();
extern void func_80077d18();
extern void ovl26_801639d0();
void ovl26_80162f98(void *arg0);
void ovl26_80163564(void *arg0);

void ovl26_80162e60(Work *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern void func_800334c8(void *, s32, s32, s32);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern S_800c76b0 D_800c76b0;

    SubWork *sub = &arg0->sub;

    if (arg0->f7 == 0) {
        arg0->f7 = 1;
        arg0->f25C |= 2;
        arg0->f1E8 = ((arg0->f2CD * 13 + 7) << 24) + 0x3F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x40);
        D_800c76b0.f19A78 &= 0xFFBF;
        arg0->f0 &= ~4;
        sub->f2 = 1;
    } else {
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            ovl26_80162f98(arg0);
            return;
        }
        func_80032b5c(arg0, 0);
    }
    arg0->f130 -= arg0->f1E0;
}

void ovl26_80162f98(void *arg0) {
    extern s32 func_80033604();
    extern S_800c76b0_u1 D_800c76b0;
    extern s32 D_800e1130;

    s16 var_v1;
    s32 *var_s2;
    u8 temp_v0;
    void *var_s0;

    if ((*(u8 *)((s8 *)(arg0) + (0x2B4))) != 0) {
        var_s2 = D_800c76b0.unk19D3C;
        var_s0 = (unsigned char *)(arg0) + 0x2B4;
    } else {
        var_s2 = &D_800e1130;
        var_s0 = (unsigned char *)(arg0) + 0x2B4;
    }
    var_v1 = -0x320;
    temp_v0 = (*(u8 *)((s8 *)(var_s0) + (0x19))) ^ 1;
    (*(u8 *)((s8 *)(var_s0) + (0x19))) = temp_v0;
    if (temp_v0 == 0) {
        var_v1 = 0x320;
    }
    (*(s16 *)((s8 *)(arg0) + (0x130))) = var_v1;
    (*(s8 *)((s8 *)(var_s0) + (0x1A))) = 0x3C;
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
    ovl26_80166a04(arg0);
    if ((((*(s32 *)((s8 *)(var_s2) + (4))) & 0xFFFF0000) == 0x01020000) && ((0xBD0 >> (func_80033604() & 0xF)) & 1)) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 5;
        (*(s8 *)((s8 *)(var_s0) + (0x26))) = 1;
    }
    (*(s8 *)((s8 *)(var_s0) + (0xA))) = 0;
    (*(s8 *)((s8 *)(var_s0) + (8))) = 0;
    (*(s8 *)((s8 *)(var_s0) + (9))) = 0;
}

void ovl26_80163094(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 func_80089d54();
    extern S_800c76b0_u2 D_800c76b0;

    u8 *p = (u8 *)arg0 + 0x2B4;
    s32 temp_v1;
    s32 var_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        D_800c76b0.unk19A78 &= 0xFFBF;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 5) << 0x18);
    }
    temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x130)));
    if (p[0x19] != 0) {
        var_v0 = temp_v1 + 0x2B;
    } else {
        var_v0 = temp_v1 - 0x2B;
    }
    (*(s16 *)((s8 *)(arg0) + (0x130))) = var_v0;
    if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
        (*(u8 *)((s8 *)(arg0) + (0x2BC))) = ovl26_D_80167298[func_80033604() & 7];
        ovl26_80162f98(arg0);
    }
}

void ovl26_80163168(Work_u3 *arg0, s32 arg1, s32 arg2) {
    extern void func_800334c8(void *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern void func_80089d54(void *, s32, s32, s32);
    extern s32 ovl26_80166d64(void *, s32, s32, s32);
    extern GlobalC76B0 D_800c76b0;
    extern Work_u3 D_800e1130;

    Work_u3 *p;

    if (arg0->f2B4 != 0) {
        p = D_800c76b0.f19D3C;
    } else {
        p = &D_800e1130;
    }
    if (arg0->f6 == 0) {
        arg0->f6 = 1;
        arg0->f1F4 = -ovl26_80166d64(arg0, p->f28, p->f30, 1);
        if (arg0->f1F4 == 0) {
            arg0->f1F4 = (func_80033604() & 1) ? 1 : -1;
        }
        arg0->f1F6 = 0x400;
        arg0->f1F4 *= 6;
    }
    arg0->f66 += arg0->f1F4;
    arg0->f1F6 -= 6;
    func_800334c8(arg0, arg1, arg2, 0);
    func_80089d54(arg0, arg1, arg2, 0x40);
    if (arg0->f1F6 < 0) {
        arg0->f5 = 1;
        *(u16 *)&arg0->f6 = 0;
    }
    ovl26_80162948(arg0);
}

void ovl26_801632a0(void *arg0) {
    ((s32 (*)()) (&ovl26_D_801672a0)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    ovl26_80162678(arg0);
}

void ovl26_801632e8(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_800334c8();
    extern s32 func_80089d54();
    extern S_800c76b0_u5 D_800c76b0;

    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s8 *)((s8 *)(arg0) + (0x2B9))) = 0xF;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 2) << 0x18) + 0x3F00);
    (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
    func_800334c8(arg0, arg1, arg2, 0);
    func_80089d54(arg0, arg1, arg2, 0x40);
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    D_800c76b0.unk19A78 |= 0x40;
    (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x2BF))) = 0x5A;
    (*(s8 *)((s8 *)(arg0) + (0x2B6))) = 0;
}

void ovl26_801633b4(Work_u6 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern void func_800334c8(void *, s32, s32, s32);
    extern s16 func_80089d54(void *, s32, s32, s32);
    extern s8 ovl26_80166838(void *);
    extern void ovl26_80166d64(void *, s32, s32, s32);
    extern GlobalC76B0_u6 D_800c76b0;
    extern Work_u6 D_800e1130;

    Work_u6 *p;
    s16 r;
    u32 flags;

    if (arg0->f2B4 != 0) {
        p = D_800c76b0.f19D3C;
    } else {
        p = &D_800e1130;
    }
    func_80032e74(arg0, p->f28, p->f30, 0x40);
    ovl26_80166d64(arg0, p->f28, p->f30, 0x300);
    func_800334c8(arg0, arg1, arg2, 0);
    r = func_80089d54(arg0, arg1, arg2, 0x40);
    func_80032b5c(arg0, 0);
    arg0->f130 -= arg0->f1E0;
    flags = *arg0->f214;
    func_80033648(arg0);
    if ((flags & 0x10000) && arg0->f206 == 0) {
        arg0->f206 = ovl26_80166838(arg0);
    }
    if (flags & 0x20000) {
        s32 hit;
        D_800c76b0.f19A78 &= ~0x40;
        arg0->f2D6++;
        arg0->f2D7++;
        hit = 0;
        if (ovl26_80166d14(arg0, 17, 40) != 0 || ovl26_80166d14(arg0, 23, 40) != 0) {
            hit = 1;
        }
        if (hit != 0) {
            arg0->f6 = 0x200;
        }
    }
    if (r != 0) {
        ovl26_80163564(arg0);
    }
}

void ovl26_80163564(void *arg0) {
    extern s32 func_80033604();

    s16 var_v1_2;
    s8 var_v1;
    void *temp_s2;

    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    (*(u8 *)((s8 *)(temp_s2) + (8))) = (u8) ovl26_D_80167298[func_80033604() & 7];
    (*(s8 *)((s8 *)(temp_s2) + (0xA))) = (s8) (ovl26_D_80167298[func_80033604() & 7] + 0x1E);
    var_v1 = 0;
    if ((*(s8 *)((s8 *)(arg0) + (0x206))) != 0) {
        var_v1 = 0xF;
    }
    (*(s8 *)((s8 *)(temp_s2) + (9))) = var_v1;
    var_v1_2 = -0x320;
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0) {
        var_v1_2 = 0x320;
    }
    (*(s16 *)((s8 *)(arg0) + (0x130))) = var_v1_2;
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    ovl26_80166a04(arg0);
}

void ovl26_80163608(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_800334c8();
    extern s32 func_80089d54();
    extern s32 ovl26_80166838();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 6) << 0x18) + 0x3F00);
    }
    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
        ovl26_80163564(arg0);
    }
    func_80032b5c(arg0, 0);
    if ((*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x10000) && ((*(s8 *)((s8 *)(arg0) + (0x206))) == 0)) {
        (*(s8 *)((s8 *)(arg0) + (0x206))) = ovl26_80166838(arg0);
    }
}

void ovl26_801636e8(void *arg0) {
    ((s32 (*)()) (&ovl26_D_801672ac)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl26_8016371c(void *arg0) {
    u8 var_a1;
    void *temp_a2;

    temp_a2 = (unsigned char *)(arg0) + 0x2B4;
    var_a1 = (*(u8 *)((s8 *)(temp_a2) + (0x26)));
    if ((*(u8 *)((s8 *)(arg0) + (8))) != 0x2E) {
        var_a1 += 8;
    }
    (*(u8 *)((s8 *)(temp_a2) + (0xC))) = var_a1;
    (*(s8 *)((s8 *)(temp_a2) + (0xB))) = 0x5A;
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~4);
    (*(s8 *)((s8 *)(temp_a2) + (2))) = 0;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0x0D000000) + 0x3F00);
    if ((*(u8 *)((s8 *)(temp_a2) + (4))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        (*(s8 *)((s8 *)(temp_a2) + (0x12))) = 1;
        (*(s8 *)((s8 *)(temp_a2) + (0x13))) = 0;
        (*(s8 *)((s8 *)(temp_a2) + (0x14))) = 0x20;
    }
}

void ovl26_801637a8(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    SVECTOR sv;
    s32 flag;
    u32 p;
    u32 off;
    s32 ang;

    func_80089d54(arg0, arg1, arg2, 0x40);
    flag = **(s32 **)((u8 *)arg0 + 0x214);
    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        if (flag & 0x10000) {
            *(u8 *)((u8 *)arg0 + 7) = 1;
            off = *(u8 *)((u8 *)arg0 + 0x25D) * 0x178;
            p = *(u32 *)((u8 *)arg0 + 0x234);
            ang = *(s16 *)((u8 *)arg0 + 0x66) + *(s16 *)(p + off + 0x5A) + (*(u8 *)((u8 *)arg0 + 0x2CD) << 11);
            sv.vz = 0;
            sv.vy = 0;
            sv.vx = 0;
            func_80037780((*(u8 *)((u8 *)arg0 + 0x2C0) << 16) | 0x1D000C00, (s16)ang, (void *)(p + 0x1060), &sv);
            func_80077d18(3, arg0);
        }
    } else if (flag & 0x20000) {
        ovl26_801639d0(arg0, arg1, arg2);
    }
}

void ovl26_801638a8(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    SVECTOR_u12 sv;
    u8 *p;
    u8 *parts;
    u8 *p2;
    u16 a;
    u16 b;
    u32 c;

    p = (u8 *)arg0 + 0x2B4;
    switch ((*(u8 *)((s8 *)(arg0) + (7)))) {
    case 0:
        if (p[0x13] == 0) {
            break;
        }
    case 1:
        (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
        p[0x12] = 2;
        p[0x13] = 0;
        p[0x14] = 0x20;
        parts = (*(u8 **)((s8 *)(arg0) + (0x234)));
        a = (*(u16 *)((s8 *)(arg0) + (0x66)));
        c = (*(u8 *)((s8 *)(arg0) + (0x2CD)));
        b = (*(u16 *)(parts + 0xD92));
        p2 = parts + 0x1060;
        sv.vz = 0;
        sv.vy = 0;
        sv.vx = 0;
        func_80037780(((*(u8 *)((s8 *)(arg0) + (0x2C0))) << 0x10) | 0x1D000C00, (s16)(a + b + (c << 0xB)), p2, &sv);
        func_80077d18(3, arg0);
        break;
    case 2:
        if (p[0x13] != 0) {
            ovl26_801639d0(arg0, arg1, arg2);
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x40);
}
