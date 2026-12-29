/* Merged Pure-C TU: ovl26/ovl26_mod_03 (22 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x38];
    s32 f224;
    s32 f228;
    u8 pad22C[0x24];
    void *f250;
    u8 pad254[8];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x31];
    s8 f2C1;
    u8 pad2C2;
    u8 f2C3;
    u8 pad2C4[9];
    u8 f2CD;
} Work;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
} GState;
typedef struct {
    u8 pad[0x19A3C];
    s32 unk19A3C;
} S_800c76b0;
typedef struct {
    u32 f00;
    u8 pad04[0x174];
} Part;
typedef struct {
    u8 pad00[8];
    u8 f08;
    u8 pad09[0x22B];
    Part *f234;
} Player;
typedef struct {
    u8 pad00[7];
    u8 f07;
    u8 pad08[0x1E0];
    s32 f1E8;
    u8 pad1EC[0x28];
    u32 *f214;
    u8 pad218[0xA0];
    s8 f2B8;
    u8 pad2B9[1];
    s16 f2BA;
} Work_u4;
typedef struct {
    u8 pad[0x19A78];
    u16 f19A78;
} S_800c76b0_u5;
typedef struct {
    u8 pad0[2];
    s8 f2;
    u8 pad3[0xF];
    s8 f12;
    u8 f13;
    s8 f14;
} SubWork;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[0x70];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x44];
    SubWork sub;
    u8 pad2C9[4];
    u8 f2CD;
} Work_u5;
typedef struct {
    u8 pad0[0x19D3C];
    void *f_19D3C;
} GlobalC76B0;
typedef struct Work_u12 Work_u12;
struct Work_u12 {
    u32 f0;
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x2C];
    s32 f224;
    s32 f228;
    u8 pad22C[0x24];
    Work_u12 *f250;
    u8 pad254[8];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x46];
    u8 f2B6;
    u8 pad2B7[1];
    u8 f2B8;
    u8 pad2B9[6];
    u8 f2BF;
    u8 f2C0;
    u8 f2C1;
    u8 pad2C2[1];
    u8 f2C3;
    u8 pad2C4[9];
    u8 f2CD;
    u8 pad2CE[0xE];
    u8 f2DC;
};
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u32 f00;
    u8 f04;
    u8 f05;
    union {
        u16 w;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } st;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0xCE];
    s16 f136;
    s16 f138;
    u8 pad13A[0xAE];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0x6];
    s16 f1F2;
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0x2C];
    u8 *f234;
    u8 pad238[0x89];
    u8 f2C1;
    u8 pad2C2;
    u8 f2C3;
    u8 pad2C4[0x9];
    u8 f2CD;
    u8 pad2CE[0xE];
    u8 f2DC;
} Work_u13;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad1[0x19A78 - 0x19A40];
    u16 f19A78;
} S_c76b0;
typedef struct {
    u8 pad[0x19A78];
    u16 f19A78;
} S_800c76b0_u14;
typedef struct {
    u32 f0;
    s32 f4;
    u8 pad8[0x128];
    s16 f130;
    u8 pad132[0xB6];
    s32 f1E8;
    u8 pad1EC[0x82];
    u8 f26E;
    u8 pad26F[0x39];
    s32 f2A8;
    s16 f2AC;
    u8 pad2AE[0x13];
    s8 f2C1;
    u8 pad2C2[1];
    s8 f2C3;
    u8 pad2C4[9];
    u8 f2CD;
    u8 pad2CE[0xB];
    u8 f2D9;
} Work_u20;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
} GlobalC76B0_u20;

extern u8 ovl26_D_801672bc[];
extern s32 ovl26_D_801672c4;
extern void (*ovl26_D_801672d0[])(void *, s32, s32);
extern s32 ovl26_D_801672dc;
extern s32 ovl26_D_801672e8;
extern s32 D_800e8ce0;
extern void (*ovl26_D_801672f0[])(void *);
extern u8 ovl26_D_8016733c[];

extern s32 func_80032bd8();
extern void ovl26_80162678();
extern s32 func_800331b8(void);
extern void func_80037780(u32, s32, void *, SVECTOR *);
extern s32 func_80059e00(s32, s32);
extern void ovl26_80166960(Work_u13 *);
extern s32 func_800837ac();
extern s32 func_800347b0();
extern s32 ovl26_80166584();
extern s32 ovl26_80166978();
extern s32 ovl26_80166a44();
extern u32 func_80033144(void *, void *);

void ovl26_801639d0(void *arg0) {
    extern s32 func_80033604();

    u8 temp_v1;
    s32 r;

    r = func_80033604();
    temp_v1 = ovl26_D_801672bc[r & 7];
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x2BE))) = (s8)(temp_v1 + 0x3C);
}

void ovl26_80163a24(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *, s32, s32)) (&ovl26_D_801672c4)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    (*(s8 *)((s8 *)(arg0) + (0x2D6))) = 1;
    (*(s8 *)((s8 *)(arg0) + (0x2D7))) = 1;
}

void ovl26_80163a70(Work *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work *, s32);
    extern s32 func_80032d14(s32, s32, s32, s32);
    extern s32 func_80032e74(Work *, s32, s32, s32);
    extern void func_80077d18(s32, Work *);
    extern void func_80089d54(Work *, s32, s32, s32);
    extern GState D_800c76b0;
    extern Work D_800e1130;

    Work *p_pl = &D_800e1130;
    s16 flag = 0;
    s16 dir;

    if (*((u8 *)&arg0->f04 + 3) == 0) {
        *((u8 *)&arg0->f04 + 3) = 1;
        arg0->f2C1 = 5;
        arg0->f2C3 = 3;
        arg0->f00 |= 2;
        arg0->f25C |= 2;
        arg0->f1E8 = (arg0->f2CD * 0x0D000000) + 0x3F00;
        D_800c76b0.f19A78 |= 0x40;
        arg0->f00 &= ~4;
        p_pl->f250 = arg0;
        p_pl->f224 = arg0->f224;
        p_pl->f04 = 0x06000000;
        p_pl->f228 = arg0->f228;
        p_pl->f26F |= 0x80;
        D_800e1130.f00 |= 0x42;
        p_pl->f1E0 = 0x64;
        p_pl->f1E4 = 0;
        func_80077d18(0xC, arg0);
    }
    func_80089d54(arg0, arg1, arg2, 0x40);
    dir = func_80032e74(p_pl, arg0->f28, arg0->f30, 0x100);
    if (dir != 0) {
        p_pl->f66 += dir;
    } else {
        flag |= 1;
    }
    if (arg0->f28C >= 0x5DDU) {
        func_80032b5c(p_pl, (s16)func_80032d14(*((s16 *)&p_pl->f28 + 1), *((s16 *)&p_pl->f30 + 1), *((s16 *)&arg0->f28 + 1), *((s16 *)&arg0->f30 + 1)) - (s16)p_pl->f66);
    } else {
        flag |= 2;
    }
    if (flag == 3) {
        *((s16 *)&arg0->f04 + 1) = 0x100;
        arg0->f2C3 = 0xFF;
    }
}

void ovl26_80163c44(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_800331fc();
    extern s32 func_80052bd0();
    extern s32 func_80052c6c();
    extern s32 func_80052d10();
    extern s32 func_80089d54();
    extern S_800c76b0 D_800c76b0;
    extern s32 D_800e1130;

    u8 *p = (u8 *)&D_800e1130;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08003F00;
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2B8))) = 0;
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + ((*(u8 *)((s8 *)(arg0) + (0x2CD))) << 0xB));
        func_800331fc(p, arg1, arg2, 0);
        {
            u16 ang = (*(u16 *)((s8 *)(arg0) + (0x66)));
            (*(s8 *)(p + 5)) = 1;
            (*(s8 *)(p + 6)) = 0;
            (*(s8 *)(p + 7)) = 0;
            (*(s16 *)(p + 0x66)) = ang + 0x800;
        }
        D_800c76b0.unk19A3C |= 0x04000100;
        func_80052bd0(3, 0);
        func_80052bd0(4, 8);
        func_80052bd0(3, 0x14);
        func_80052c6c(0x14, 0xC8, 0);
        func_80052d10(0x1E, 0xC8, 0x32, 0x14);

    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x09003F00;
            return;
        }
        return;
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        }
        break;
    }
}

void ovl26_80163dd8(Work_u4 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80052bd0(s32, s32);
    extern void func_80052c6c(s32, s32, s32);
    extern void func_80052d10(s32, s32, s32, s32);
    extern void func_80077d18(s32, Work_u4 *);
    extern s32 func_80089d54(Work_u4 *, s32, s32, s32);
    extern void ovl26_80166b98(void *, u32, s32);
    extern Player D_800e1130;

    Player *pl = &D_800e1130;
    u32 flags;
    u32 i;

    switch (arg0->f07) {
    case 0:
        arg0->f07 = 1;
        arg0->f1E8 = 0x0A003F00;
        func_80052c6c(0x14, 0x78, 0);
        func_80052d10(0x1E, 0x78, 0x28, 0x14);
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            arg0->f07 = 2;
            arg0->f1E8 = 0x3F00;
        }
        flags = *arg0->f214;
        if (flags & 0x10000) {
            func_80052bd0(0x1E, 0);
            func_80052c6c(3, 0xC8, 5);
            func_80052c6c(3, 0xC8, 0xF);
            func_80052c6c(8, 0xC8, 0x19);
            func_80052d10(0x3C, 0xC8, 0, 0x21);
            pl->f234[8].f00 &= ~1;
            if (pl->f08 & 1) {
                for (i = 0xF; i < 0x13; i++) {
                    s32 off = i * sizeof(Part);
                    *(u32 *)((u8 *)pl->f234 + off) &= ~1;
                }
            }
            func_80077d18(7, arg0);
            ovl26_80166b98(pl, 8, 8);
        }
        if (flags & 0x20000) {
            ovl26_80166b98(arg0, (u8)((func_80033604() & 0xFF) % 3 + 0xB), 4);
            if (!(func_80033604() & 3)) {
                ovl26_80166b98(arg0, (u8)((func_80033604() & 0xFF) % 3 + 0xB), 5);
            }
        }
        if (flags & 0x40000) {
            ovl26_80166b98(pl, 8, 8);
        }
        break;
    case 2:
        arg0->f2B8 = 1;
        arg0->f2BA = 0x100;
        if (!(func_80033604() & 0xF)) {
            ovl26_80166b98(arg0, (u8)((func_80033604() & 0xFF) % 3 + 0xB), 4);
        }
        func_80089d54(arg0, arg1, arg2, 0x40);
        break;
    }
}

void ovl26_801640ac(Work_u5 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80089d54(void *, s32, s32, s32);
    extern void ovl26_80166b98(void *, u8, s32);
    extern S_800c76b0_u5 D_800c76b0;

    SubWork *sub = &arg0->sub;

    if (*((u8 *)arg0 + 6) == 0) {
        *((u8 *)arg0 + 6) = 1;
        arg0->f1E8 = ((arg0->f2CD * 13) << 24) + 0x3F00;
        arg0->f25C |= 2;
        sub->f12 = 1;
        sub->f13 = 0;
        sub->f14 = 8;
        D_800c76b0.f19A78 &= 0xFFBF;
        sub->f2 = 0;
    } else {
        if ((func_80033604() & 7) == 0) {
            ovl26_80166b98(arg0, (func_80033604() & 0xFF) % 3 + 11, 4);
        }
        if (sub->f13 != 0) {
            arg0->f4 = 0x01010000;
            arg0->f26F &= 0x7F;
        }
    }
    func_80089d54(arg0, arg1, arg2, 0x40);
}

void ovl26_801641e8(void *arg0, s32 arg1, s32 arg2) {
    ovl26_D_801672d0[(*(u8 *)((s8 *)(arg0) + (6)))](arg0, arg1, arg2);
    (*(s8 *)((s8 *)(arg0) + (0x2D6))) = 1;
    (*(s8 *)((s8 *)(arg0) + (0x2D7))) = 1;
}

void ovl26_80164234(void *arg0) {
    extern s32 func_80032d14();
    extern GlobalC76B0 D_800c76b0;
    extern s32 D_800e1130;

    void *target;

    if (*(u8 *)((u8 *)arg0 + 0x2B4) != 0) {
        target = D_800c76b0.f_19D3C;
    } else {
        target = &D_800e1130;
    }
    *(s8 *)((u8 *)arg0 + 0x25C) = 1;
    *(s8 *)((u8 *)arg0 + 0x25D) = 0;
    if (*(u16 *)((u8 *)arg0 + 0x1AA) == 0x6005) {
        if (*(s16 *)((u8 *)arg0 + 0x270) != 0) {
            *(s16 *)((u8 *)arg0 + 6) = 0x100;
        }
    } else if ((*(u8 *)((u8 *)arg0 + 0x2B4) != 0 && (*(u32 *)((u8 *)arg0 + 0x290) & 0x3FFFFFFF) < 0xFA0U) ||
               (*(u8 *)((u8 *)arg0 + 0x2B4) == 0 && *(u32 *)((u8 *)arg0 + 0x28C) < 0xFA0U)) {
        if (*(s16 *)((u8 *)target + 0x1F2) >= 0) {
            *(s16 *)((u8 *)arg0 + 6) = 0x100;
        }
    }
    *(s16 *)((u8 *)arg0 + 0x66) = func_80032d14(*(s16 *)((u8 *)arg0 + 0x2A), *(s16 *)((u8 *)arg0 + 0x32),
                                                *(s16 *)((u8 *)target + 0x2A), *(s16 *)((u8 *)target + 0x32));
    *(s8 *)((u8 *)arg0 + 0x2C1) = 8;
    *(s8 *)((u8 *)arg0 + 0x2C3) = 3;
}

void ovl26_80164328(void *arg0) {
    extern s32 func_80077d18();

    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1E2))) = 0xF0U;
        (*(s8 *)((s8 *)(arg0) + (0x2B6))) = 0;
        (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & ~0x400) | 4);
    }
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x50;
    (*(u16 *)((s8 *)(arg0) + (0x1E2))) = temp_v0;
    if ((s16) temp_v0 >= 0x281) {
        (*(u16 *)((s8 *)(arg0) + (0x1E2))) = 0x280U;
    }
    func_80032bd8(arg0, 0, 0);
    if ((*(s32 *)((s8 *)(arg0) + (0x2C))) >= (*(s16 *)((s8 *)(arg0) + (0x25E)))) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~8);
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF);
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x25E)));
        func_80077d18(0xA, arg0);
    }
}

void ovl26_801643f4(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case 0:
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0xF;
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x25D))) = 9;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFE);
        
    case 1:
        if ((func_80089d54(arg0, arg1, arg2, 0x40) != 0) || (func_80089d54(arg0, arg1, arg2, 0x40) != 0)) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C000000;
            func_80089d54(arg0, arg1, arg2, 0x10040);
            (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 0x44;
            (*(s8 *)((s8 *)(arg0) + (0x2C3))) = 3;
            return;
        }
        return;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x10040);
        func_80089d54(arg0, arg1, arg2, 0x10040);
        if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x20000) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 1;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        }
        break;
    }
}

void ovl26_8016454c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    u16 temp_v0;
    u16 temp_v0_2;
    u8 temp_v1;
    void *temp_s1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s1 = (u8 *)arg0 + 0x2B4;
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x804);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 0xC) << 0x18) + 0x760000);
        func_80089d54(arg0, arg1, arg2, 0x100);
        (*(s8 *)((s8 *)(temp_s1) + (0xD))) = 9;
        (*(s8 *)((s8 *)(temp_s1) + (0xF))) = 3;
        (*(s16 *)((s8 *)(temp_s1) + (6))) = 0x60;
        (*(s8 *)((s8 *)(temp_s1) + (4))) = 1;
        (*(s8 *)((s8 *)(temp_s1) + (0x25))) = 1;
        (*(u16 *)((s8 *)(arg0) + (0x212))) = 0x1000;
        break;
    case 1:
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x212))) + 4;
        (*(u16 *)((s8 *)(arg0) + (0x212))) = temp_v0;
        if ((s16) temp_v0 >= 0x1101) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(u16 *)((s8 *)(arg0) + (0x212))) = 0x1100;
        }
        break;
    case 2:
        temp_v0_2 = (*(u16 *)((s8 *)(arg0) + (0x212))) - 4;
        (*(u16 *)((s8 *)(arg0) + (0x212))) = temp_v0_2;
        if ((s16) temp_v0_2 < 0x1001) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            (*(u16 *)((s8 *)(arg0) + (0x212))) = 0x1000;
        }
        break;
    }
    (*(s8 *)((s8 *)(temp_s1) + (0x22))) = 1;
    (*(s8 *)((s8 *)(temp_s1) + (0x23))) = 1;
    ovl26_80162678(arg0);
}

void ovl26_80164698(void *arg0) {
    ((void (*)(void *))(*(s32 *)((u32)&ovl26_D_801672dc + ((u32)(*(u8 *)((s8 *)(arg0) + (6))) << 2))))(arg0);
    (*(s8 *)((s8 *)(arg0) + (0x2D6))) = 1;
    (*(s8 *)((s8 *)(arg0) + (0x2D7))) = 1;
}

void ovl26_801646e4(Work_u12 *arg0, s32 arg1, s32 arg2) {
    extern s16 func_80032e74(void *, s32, s32, s32);
    extern void func_800331fc(void *, s32, s32, s32);
    extern void func_80077d18(s32, void *);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern Work_u12 D_800e1130;

    Work_u12 *s1 = &D_800e1130;
    s16 turn;

    if (*((u8 *)arg0 + 7) == 0) {
        u8 tmp = arg0->f2B8;
        *((u8 *)arg0 + 7) = 1;
        arg0->f2B6 = 1;
        arg0->f1F4 = 30;
        arg0->f1F6 = 45;
        arg0->f2DC = 131;
        arg0->f2C1 = 5;
        arg0->f2C3 = 3;
        arg0->f2B8 = 0;
        arg0->f2BF = 90;
        arg0->f1E8 = ((arg0->f2CD * 13 + 8) << 24) + 0x3F00;
        arg0->f2C0 = tmp;
        arg0->f25C |= 2;
        s1->f250 = arg0;
        s1->f224 = arg0->f224;
        s1->f4 = 0x05000000;
        s1->f228 = arg0->f228;
        s1->f26F |= 0x80;
        s1->f0 |= 0x42;
        func_800331fc(s1, arg1, arg2, 0);
        func_80077d18(13, arg0);
    }
    turn = func_80032e74(s1, arg0->f28, arg0->f30, 0x100);
    if (turn != 0) {
        s1->f66 += turn;
    }
    if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
        *(u16 *)((u8 *)arg0 + 6) = 0x100;
        s1->f66 = arg0->f66 + ((arg0->f2CD ^ 1) << 11);
    }
}

void ovl26_8016485c(Work_u13 *arg0, s32 arg1, s32 arg2) {
    extern void func_800331fc(Work_u13 *, s32, s32, s32);
    extern void func_80077d18(s32, Work_u13 *);
    extern s32 func_80089d54(Work_u13 *, s32, s32, s32);
    extern S_c76b0 D_800c76b0;
    extern Work_u13 D_800e1130;

    SVECTOR vec;
    Work_u13 *pl = &D_800e1130;
    s32 r;

    switch (arg0->st.b.f07) {
    case 0:
        arg0->st.b.f07 = 1;
        arg0->f2C1 = 3;
        arg0->f2C3 = 3;
        arg0->f1E8.w = ((arg0->f2CD * 13 + 9) << 24) + 0x3F00;
    case 1:
        if (--arg0->f1F6 == 0) {
            arg0->st.b.f07 = 2;
            arg0->f2DC--;
        }
        break;
    case 2:
        if ((D_800c76b0.f19A78 & 0x20) && arg0->f2CD == 0) {
            arg0->f05 = 6;
            arg0->st.w = 0x200;
            func_800331fc(pl, arg1, arg2, 0);
            ovl26_80163dd8(arg0, arg1, arg2);
            pl->f04 = 6;
            pl->f05 = 2;
            pl->st.b.f06 = 0;
            pl->st.b.f07 = 0;
            D_800c76b0.f19A3C |= 0x04000100;
            return;
        }
        arg0->st.b.f07 = 3;
        arg0->f206 = 3;
        arg0->f207 = 1;
        func_80077d18(3, arg0);
    case 3:
        if (--arg0->f207 == 0) {
            u8 *p = arg0->f234;
            vec.vx = arg0->f2CD ? -0xC8 : 0xC8;
            vec.vy = -0x1C2;
            vec.vz = 0;
            func_80037780(0x1D030C00, (s16)(arg0->f66 + (arg0->f2CD << 11)), p + 0x1060, &vec);
            arg0->f207 = 4;
            if (--arg0->f206 == 0) {
                arg0->st.b.f07 = 1;
                arg0->f1F6 = 0x19;
                r = func_80059e00(0x14, 0);
                if (r != 2) {
                    pl->st.b.f06 = 2;
                    pl->st.b.f07 = 0;
                    if (r != 0) {
                        D_800c76b0.f19A78 |= 0x20;
                    }
                } else {
                    pl->f00 &= ~0x42;
                    ovl26_80166960(pl);
                    arg0->f136 = 0x12C;
                    arg0->f138 = 0x12C;
                    arg0->st.w = 0x200;
                    arg0->f00 |= 4;
                    arg0->f00 &= ~2;
                }
            }
        }
        break;
    }

    if (func_80089d54(arg0, arg1, arg2, 0x40)) {
        arg0->f1E8.b.b2 = 0x3F;
    }
    arg0->f1F4 -= func_800331b8();
    if ((arg0->f1F4 < 0 && pl->f1F2 >= 0) || !(arg0->f2DC & 0x7F)) {
        arg0->st.w = 0x200;
        pl->f05 = 2;
        pl->st.b.f06 = 0;
        pl->st.b.f07 = 0;
        arg0->f2DC = 0;
    }
}

void ovl26_80164b98(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();
    extern S_800c76b0_u14 D_800c76b0;

    void *temp_s1;

    temp_s1 = (u8 *)arg0 + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 0xB) << 0x18) + 0x3F00);
        (*(u8 *)((s8 *)(temp_s1) + (4))) = (*(u8 *)((s8 *)(temp_s1) + (0xC)));
    }
    if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(temp_s1) + (8))) = 0x1E;
        (*(s8 *)((s8 *)(temp_s1) + (0xA))) = 0x1E;
        (*(s8 *)((s8 *)(temp_s1) + (9))) = 0x2D;
        D_800c76b0.f19A78 &= 0xFF7F;
        (*(s8 *)((s8 *)(arg0) + (0x2B6))) = 0;
        (*(s32 *)(arg0)) &= ~0x42;
    }
}

void ovl26_80164c64(void *arg0) {
    ((s32 (*)()) (&ovl26_D_801672e8)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl26_80164c98(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C000000;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        func_80089d54(arg0, arg1, arg2, 0x10040);
        (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 8;
        (*(s8 *)((s8 *)(arg0) + (0x2C3))) = 3;
    }
    if (func_800837ac(&D_800e8ce0, 0x5F) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    }
}

void ovl26_80164d18(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    u8 temp_v1;
    void *temp_s2;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x33;
        
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x10040) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x7F00;
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) != 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) - 1);
            (*(s8 *)((s8 *)(temp_s2) + (0xD))) = 4;
            (*(s8 *)((s8 *)(temp_s2) + (0xF))) = 3;
            return;
        }
        return;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x20);
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 1;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
            (*(s8 *)((s8 *)(arg0) + (0x2C9))) = 0;
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF);
            (*(s8 *)((s8 *)(temp_s2) + (0xA))) = 0x2D;
        }
        break;
    }
}

void ovl26_80164e0c(void *arg0) {
    s32 idx = (*(u8 *)((s8 *)(arg0) + (5))) - 1;
    ovl26_D_801672f0[idx](arg0);
    ovl26_80166a44(arg0);
    ovl26_80166584(arg0);
    func_800347b0(arg0, (s16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + ((*(u8 *)((s8 *)(arg0) + (0x2CD))) << 0xB)));
    ovl26_80166978(arg0);
}

void ovl26_80164e88(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_800334c8();
    extern s32 func_80033604(void);
    extern f32 func_80077d18();
    extern s32 ovl26_80166b98();

    u8 temp_v0;

    if (*(u8 *)((s8 *)arg0 + 0x2D9) == 0) {
        *(s8 *)((s8 *)arg0 + 0x2C1) = 6;
        *(s8 *)((s8 *)arg0 + 0x2C3) = 3;
    }
    if (*(u8 *)((s8 *)arg0 + 5) != 1) {
        if (((*(u8 *)((s8 *)arg0 + 0x26E) % 3) & 0xFF) || (*(u8 *)((s8 *)arg0 + 0x2D9) != 0)) {
            ovl26_80166b98(arg0, 0xA, 1);
        } else {
            ovl26_80166b98(arg0, ((func_80033604() & 1) * 4) | 3, 1);
        }
    }
    if (*(u8 *)((s8 *)arg0 + 5) != 0x10) {
        func_80077d18(2, arg0);
    }
    func_800334c8(arg0, arg1, arg2, 0);
    temp_v0 = *(u8 *)((s8 *)arg0 + 0x2CA);
    if (temp_v0 != 0) {
        *(s32 *)((s8 *)arg0 + 4) = (temp_v0 << 0x10) + (*(u8 *)((s8 *)arg0 + 0x2CB) << 8) + *(u8 *)((s8 *)arg0 + 0x2CC) + 0x01000000;
        return;
    }
    *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
    *(s8 *)((s8 *)arg0 + 0x2C1) = 3;
    *(s8 *)((s8 *)arg0 + 0x2C3) = 3;
    *(u8 *)((s8 *)arg0 + 0x25C) &= 0xFD;
}

void ovl26_80164fc8(Work_u20 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern void func_800334c8(void *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern void func_80077d18(s32, void *);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern void ovl26_80166b98(void *, s32, s32);
    extern GlobalC76B0_u20 D_800c76b0;
    extern s32 D_800e1130;

    if (arg0->f2D9 != 0) {
        ovl26_80164e88(arg0, arg1, arg2);
        return;
    }
    if (*((u8 *)arg0 + 6) == 0) {
        *(u16 *)((u8 *)arg0 + 6) = 0x100;
        D_800c76b0.f19A78 &= ~0x40;
        { s32 t = func_80033144(arg0, &D_800e1130) & 0xFF; s32 b = arg0->f2CD * 13 + 3; arg0->f1E8 = (t + b) << 24; }
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x400);
        arg0->f2A8 = 0;
        arg0->f2AC = 0;
        if (arg0->f2D9 == 0) {
            arg0->f2C1 = 6;
            arg0->f2C3 = 3;
        }
        if ((arg0->f26E % 3) != 0 || arg0->f2D9 != 0) {
            ovl26_80166b98(arg0, 10, 0);
        } else {
            ovl26_80166b98(arg0, ((func_80033604() & 1) << 2) | 3, 0);
        }
        func_80077d18(11, arg0);
        arg0->f0 &= ~4;
        return;
    }
    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
        if (arg0->f2D9 == 0) { arg0->f4 = 0x01010000; } else { arg0->f4 = 0x01090000; }
        arg0->f130 = (arg0->f2CD == 0) ? 800 : -800;
        return;
    }
    func_80032b5c(arg0, 0);
}

void ovl26_801651ac(void *arg0) {
    extern s32 func_80033604();
    extern f32 func_80077d18();
    extern s32 ovl26_80166b98();

    if ((*(u8 *)((s8 *)(arg0) + (0x2D9))) == 0) {
        (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 6;
        (*(s8 *)((s8 *)(arg0) + (0x2C3))) = 3;
    }
    ovl26_80166b98(arg0, ovl26_D_8016733c[func_80033604() & 7], 0);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0x12) {
        ovl26_80166b98(arg0, ovl26_D_8016733c[func_80033604() & 7], 1);
    }
    func_80077d18(2, arg0);
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x2CA))) << 0x10) + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) << 8) + (*(u8 *)((s8 *)(arg0) + (0x2CC))) + 0x01000000);
}
