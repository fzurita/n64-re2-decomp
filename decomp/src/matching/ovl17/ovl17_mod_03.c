/* Merged Pure-C TU: ovl17/ovl17_mod_03 (14 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x19A78];
    u16 unk_19A78;
} GlobalC76B0;
typedef struct {
    s32 w[8];
} Chunk32;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f04;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x36];
    u16 f66;
    u8 pad68[0xB8];
    Chunk32 f120;
    u8 pad140[0xA0];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xBE];
    s16 f2B6;
    u8 pad2B8[6];
    s8 f2BE;
    u8 pad2BF[3];
    u16 f2C2;
    u8 pad2C4[4];
    s32 f2C8;
    u8 pad2CC[6];
    s8 f2D2;
} Work;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
} GState;
typedef struct {
    s32 d[8];
} Block32;
typedef struct {
    u8 pad00[5];
    s8 f05;
    s16 f06;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1C0];
    s16 f1F4;
    u8 pad1F6[0x68];
    s16 f25E;
    u8 pad260[0x6D];
    s8 f2CD;
    u8 pad2CE[5];
    u8 f2D3;
} Work_u6;
typedef struct {
    u8 pad00[0x19D3C];
    Work_u6 *f19D3C;
} GState_u6;
typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0xBB];
    u16 f2C2;
    u8 pad2C4[8];
    u8 f2CC;
} Work_u9;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u16 h0, h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x1B0];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0xBB];
    u16 f2C2;
    u8 pad2C4[4];
    s32 f2C8;
    u8 pad2CC;
    u8 f2CD;
    u8 pad2CE[4];
    s8 f2D2;
} Work_u10;
typedef struct {
    u8 pad00[0x19A78];
    u16 f19A78;
} GState_u10;
typedef struct Work_u11 Work_u11;
struct Work_u11 {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    u16 f64;
    u16 f66;
    s16 f68;
    u8 pad6A[0xB6];
    Chunk32 f120;
    u8 pad140[0xA0];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0xCA];
    s16 f2B6;
    u8 pad2B8[6];
    u8 f2BE;
    u8 pad2BF[2];
    s8 f2C1;
    s16 f2C2;
    u8 pad2C4[8];
    u8 f2CC;
    u8 pad2CD[1];
    u8 f2CE;
    u8 pad2CF[3];
    s8 f2D2;
    u8 pad2D3[9];
    Work_u11 *f2DC;
};
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
} GlobalC76B0_u11;

extern u16 ovl17_D_80167df2;
extern s32 ovl17_D_80167e3c;
extern Work_u6 D_800e1130;
extern s16 ovl17_D_80167e5c[];

extern s32 func_800667d4();
extern s32 ovl17_80162454();
extern s32 ovl17_80166b94();
extern s32 ovl17_80166d58();
extern s32 ovl17_80166e18();
extern f32 func_80077d18();
extern s32 ovl17_80166b04();
extern s32 ovl17_801671ec();
extern s32 func_80032e74();
extern s32 ovl17_801669f8();
extern s32 func_80074d64(s32, s32);
extern void func_80032bd8(void *, s32, s32);
extern s32 ovl17_8016741c();
extern s32 func_80033648();
extern s32 ovl17_80162c2c();
extern s16 ovl17_801645e8();
void ovl17_80163908(Work_u6 *arg0, s32 arg1, s32 arg2);

void ovl17_801630a8(void *arg0) {
    extern s32 func_80040bb4();
    extern GlobalC76B0 D_800c76b0;

    void *s1;
    s32 s2;
    s32 dx;
    s32 dz;
    s32 ok;

    ovl17_80162454(arg0);
    s1 = *(void **)((s8 *)arg0 + 0x2DC);
    s2 = 0x270F;
    if (s1 != NULL && *(u8 *)((s8 *)s1 + 4) != 7) {
        dx = *(s32 *)((s8 *)arg0 + 0x28) - *(s32 *)((s8 *)s1 + 0x28);
        dz = *(s32 *)((s8 *)arg0 + 0x30) - *(s32 *)((s8 *)s1 + 0x30);
        s2 = func_80040bb4(dx * dx + dz * dz);
        if (*(u8 *)((s8 *)s1 + 0x2BE) < 2U) {
            s2 = 0x270F;
        }
    }
    if (func_800667d4((s8 *)arg0 + 0x28, 0x320, 1 << *(u8 *)((s8 *)arg0 + 0x1A2), 0x200) == 0 &&
        func_800667d4((s8 *)arg0 + 0x28, 0x320, 1 << *(u8 *)((s8 *)arg0 + 0x1A2), 0x400) != 0) {
        if (s2 < 0x9C4) {
            *(s8 *)((s8 *)arg0 + 5) = (s1 != NULL) ? 0xB : 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
        } else if (*(u8 *)((s8 *)arg0 + 0x2CE) == 0 && !(D_800c76b0.unk_19A78 & 0x20)) {
            *(u8 *)((s8 *)arg0 + 0x2CC) = ovl17_80166b94(arg0);
            if (*(u8 *)((s8 *)arg0 + 0x2CC) != 0) {
                { u32 z = (u32)arg0; if ((z << 1) & 1U) { *(u8 *)((s8 *)arg0 + 0x2CC) = 0; } }
                ok = 0;
                *(u8 *)((s8 *)arg0 + 0x2CC) -= 1;
                if (ovl17_80166d58(arg0, 0x400) == 0) {
                    ok = ovl17_80166d58(arg0, -0x400) == 0;
                }
                if (ok != 0 && ovl17_80166e18(arg0, *(s32 *)((s8 *)arg0 + 0x2C4), *(u8 *)((s8 *)arg0 + 0x2CC)) != 0) {
                    *(s8 *)((s8 *)arg0 + 5) = 0xA;
                    *(s16 *)((s8 *)arg0 + 6) = 0;
                    *(s8 *)((s8 *)arg0 + 0x2D2) = 1;
                    D_800c76b0.unk_19A78 |= 0x20;
                }
            }
        } else {
            *(s8 *)((s8 *)arg0 + 5) = 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
        }
    }
}

s32 ovl17_80163264(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80033604();
    extern s32 func_80089d54();
    extern s32 ovl17_80167938();

    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s0;
    u16 temp_v0_3;
    u16 temp_v0_5;
    u8 temp_v0_4;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        
    case 1:
        temp_v0 = func_80089d54(arg0, arg1, arg2, 0x400);
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x64;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + temp_v0);
        func_80032b5c(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x2B6))));
        break;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000300;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((func_80033604() & 0x1F) + 0x2D);
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
        
    case 3:
        temp_v0_2 = ovl17_80166b04(arg0, 0x40);
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + temp_v0_2);
        func_80089d54(arg0, arg1, arg2, 0x400);
        if ((temp_v0_2 << 0x10) == 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 4U;
        }
        temp_v0_3 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_3;
        if ((s16) temp_v0_3 == -1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 6U;
        }
        break;
    case 4:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 5U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((func_80033604() & 0x1F) + 0xA);
        (*(u8 *)((s8 *)(arg0) + (0x206))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x12C;
        
    case 5:
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + ovl17_80166b04(arg0, 0x10));
        func_80032b5c(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x2B6))));
        func_80089d54(arg0, arg1, arg2, 0x400);
        temp_v0_4 = (*(u8 *)((s8 *)(arg0) + (0x206))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x206))) = temp_v0_4;
        if ((temp_v0_4 << 0x18) == 0) {
            func_80077d18(3, arg0);
            ovl17_801671ec(arg0, 0x8A, (s16) (*(u16 *)((s8 *)(arg0) + (0x66))));
            (*(u8 *)((s8 *)(arg0) + (0x206))) = 0xCU;
        }
        temp_v0_5 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_5;
        var_s0 = 0;
        if (((s16) temp_v0_5 == -1) || ((ovl17_80166b04(arg0, 0x200) << 0x10) != 0)) {
            var_s0 = 1;
        }
        if ((var_s0 != 0) || ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) || ((*(u8 *)((s8 *)(arg0) + (0xD))) != 0xFF)) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 6U;
        }
        break;
    case 6:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x07000300;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x64;
        (*(u8 *)((s8 *)(arg0) + (6))) = 7U;
        
    case 7:
        func_80032b5c(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x2B6))));
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80089d54(arg0, arg1, arg2, 0x400));
        break;
    case 8:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(s16 *)((s8 *)(arg0) + (0x2B4))) = 0x3C;
        break;
    }
    return ovl17_80167938(arg0);
}

void ovl17_80163518(Work *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work *, s16);
    extern s32 func_80089d54(Work *, s32, s32, s32);
    extern void ovl17_80167938(Work *);
    extern GState D_800c76b0;
    extern Chunk32 ovl17_D_80167d10[];

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f04.b.b2 = 1;
        arg0->f66 &= 0xFFF;
        arg0->f1F4 = (arg0->f2C2 - arg0->f66) & 0xFFF;
        arg0->f1F6 = 0x18;
        if (arg0->f1F4 & 0x800) {
            arg0->f1F4 = (arg0->f66 - arg0->f2C2) & 0xFFF;
            arg0->f1F6 = -arg0->f1F6;
        }
        arg0->f1E8 = 0x03000300;
    case 1:
        if (arg0->f1F4 > 0) {
            arg0->f66 += arg0->f1F6;
            arg0->f1F4 -= 0x18;
        } else {
            arg0->f04.b.b2 = 2;
            arg0->f66 = arg0->f2C2;
        }
        func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        arg0->f04.b.b2 = 3;
        arg0->f1E0 = 0x19;
        arg0->f1E4 = 0;
        arg0->f120 = ovl17_D_80167d10[1];
        arg0->f1E8 = 0x0E000300;
    case 3:
        func_80032b5c(arg0, arg0->f2B6);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f04.w = 0x01000000;
            arg0->f2BE = 2;
            arg0->f1E0 = 0x1C2;
            func_80032b5c(arg0, arg0->f2B6);
            arg0->f2D2 = 0;
            arg0->f2C += 0x4E2;
            arg0->f2C8 = arg0->f2C;
            D_800c76b0.f19A78 &= ~0x20;
            ovl17_80163908(arg0, arg1, arg2);
        }
        break;
    }
    ovl17_80167938(arg0);
}

void ovl17_8016373c(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80089d54();
    extern s32 ovl17_80167938();

    u16 temp_v0;
    void *temp_a2;

    temp_a2 = (*(s32 **)((s8 *)(arg0) + (0x2DC)));
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000300;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x3CU;
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = func_80032e74(arg0, (*(s32 *)((s8 *)(temp_a2) + (0x28))), (*(s32 *)((s8 *)(temp_a2) + (0x30))), 0x40);
    }
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(u16 *)((s8 *)(arg0) + (0x1F6))));
    func_80089d54(arg0, arg1, arg2, 0x400);
    ovl17_80167938(arg0);
    ovl17_801669f8(arg0, 1);
    (*(u16 *)((s8 *)(arg0) + (0x1E0))) += ovl17_D_80167df2;
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    }
    if (!((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1)) {
        func_80032b5c(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x2B6))));
    }
}

void ovl17_80163834(void *arg0) {
    ((s32 (*)()) (&ovl17_D_80167e3c)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl17_80163868(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();
    extern Block32 ovl17_D_80167d10[];

    if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) & 1) {
        (*(s16 *)((s8 *)(arg0) + (0x68))) = 0;
        (*(u16 *)((s8 *)(arg0) + (0x64))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x66)));
    } else {
        (*(u16 *)((s8 *)(arg0) + (0x64))) = 0U;
        (*(s16 *)((s8 *)(arg0) + (0x68))) = 0x400;
    }
    *(Block32 *)((u8 *)arg0 + 0x120) = ovl17_D_80167d10[2];
    (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x2C2))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x300;
    func_80089d54(arg0, arg1, arg2, 0x400);
}

void ovl17_80163908(Work_u6 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);
    extern GState_u6 D_800c76b0;

    Work_u6 *target;
    s32 dy;
    s32 h;

    ovl17_80163868(arg0, arg1, arg2);
    if (arg0->f2D3 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    dy = target->f2C - arg0->f2C;
    if (dy >= 0xDAD) {
        h = func_80074d64(arg0->f28, arg0->f30);
        if (h >= arg0->f25E) {
            arg0->f1F4 = (dy - 0xDAC) / 100;
        } else {
            s32 base = arg0->f2C + 0x898;
            arg0->f1F4 = (h - base) / 100;
            if (arg0->f1F4 < 0) {
                arg0->f1F4 = 0;
            }
        }
        if (arg0->f1F4 != 0) {
            s32 r = func_80033604();
            arg0->f05 = 1;
            arg0->f2CD = 2;
            arg0->f06 = 0;
            arg0->f1F4 += r & 3;
            return;
        }
    }
    arg0->f05 = 2;
    arg0->f06 = 0x100;
    arg0->f1F4 = (func_80033604() & 0xF) + 0x1E;
}

void ovl17_80163a54(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 func_80089d54();
    extern s32 ovl17_80166cbc();
    extern s32 ovl17_80167938();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x64;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000300;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) != 0) {
        ovl17_80166cbc(arg0, 0, 0, 0);
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) - 1);
    }
    func_80089d54(arg0, arg1, arg2, 0x400);
    ovl17_80167938(arg0);
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(u8 *)((s8 *)(arg0) + (5))) = (u8) (*(u8 *)((s8 *)(arg0) + (0x2CD)));
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((func_80033604() & 0xF) + 0xF);
    }
}

void ovl17_80163b24(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 func_80089d54();

    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x300;
    }
    func_80089d54(arg0, arg1, arg2, 0x400);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2D3))) != 0 ? ((u32) ((*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF) < 0xBB8U) : ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0xBB8U)) {
            if ((0x340 >> (func_80033604() & 0xF)) & 1) {
                (*(s8 *)((s8 *)(arg0) + (5))) = 7;
            } else {
                (*(s8 *)((s8 *)(arg0) + (5))) = 3;
            }
        } else {
            (*(s8 *)((s8 *)(arg0) + (5))) = 3;
        }
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void ovl17_80163be8(Work_u9 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80089d54(void *, s32, s32, s32);
    extern void ovl17_80166c70(void *, s32);
    extern s32 ovl17_80166f84(void *, s32);
    extern void ovl17_80167938(void *);

    switch (arg0->f6) {
    case 0:
        arg0->f6 = 1;
        arg0->f1F6 = ovl17_80166f84(arg0, 0x20);
        if (arg0->f1F6 == 0) {
            arg0->f5 = 7;
            *(u16 *)&arg0->f6 = 0;
            break;
        }
        arg0->f1F4 = (arg0->f1F6 > 0) ? 0x400 : -0x400;
        if (arg0->f2CC == 0) {
            arg0->f1F4 = -arg0->f1F4;
        }
    case 1:
        arg0->f6 = 2;
        arg0->f206 = (func_80033604() & 0xF) + 0xF;
        arg0->f1E8 = 0x02000300;
    case 2:
        ovl17_80166c70(arg0, arg0->f1F6);
        if ((arg0->f2C2 & 0xFFF) == (arg0->f1F4 & 0xFFF)) {
            arg0->f5 = 6;
            *(u16 *)&arg0->f6 = 0;
        } else if (--arg0->f206 == 0) {
            arg0->f6 = 3;
            arg0->f206 = (func_80033604() & 0xF) + 1;
            arg0->f1E8 = 0x300;
        }
        break;
    case 3:
        if (--arg0->f206 == 0) {
            arg0->f6 = 1;
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x400);
    ovl17_80167938(arg0);
}

void ovl17_80163d6c(Work_u10 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80089d54(Work_u10 *, s32, s32, s32);
    extern void ovl17_80166c70(Work_u10 *, s16);
    extern void ovl17_80166cbc(Work_u10 *, s32, s32, s32);
    extern void ovl17_80167938(Work_u10 *);
    extern GState_u10 D_800c76b0;

    s32 v;
    u16 av;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f04.b.b2 = 1;
        if (arg0->f2CD == 0) {
            s16 *tbl = ovl17_D_80167e5c;
            arg0->f1F6 = tbl[func_80033604() & 7];
        } else {
            arg0->f1F6 = 0x40;
        }
        arg0->f2D2 = 1;
    case 1:
        arg0->f04.b.b2 = 2;
        if (arg0->f2CD == 0) {
            arg0->f206 = (func_80033604() & 0xF) + 0xF;
        } else {
            arg0->f206 = -1;
        }
        v = arg0->f1F6;
        if (v < 0) {
            v = -v;
        }
        if (v == 0x20) {
            arg0->f1E8 = 0x02000300;
        } else {
            arg0->f1E8 = 0x01000300;
        }
    case 2:
        ovl17_80166c70(arg0, arg0->f1F6);
        v = arg0->f1F6;
        if (v < 0) {
            v = -v;
        }
        {
            u16 ang = arg0->f2C2;
            s32 off;
            av = v;
            off = av - 0x800;
            if ((((ang & 0xFFF) + off) & 0xFFF) <= av * 2) {
                if (D_800c76b0.f19A78 & 0x20) {
                    arg0->f04.b.b2 = 4;
                    arg0->f1E8 = 0x300;
                } else {
                    arg0->f04.b.b2 = 5;
                }
            }
        }
        if (--arg0->f206 == 0) {
            arg0->f04.b.b2 = 3;
            arg0->f206 = (func_80033604() & 0xF) + 0xF;
            arg0->f1E8 = 0x300;
        }
        break;
    case 3:
        if (--arg0->f206 == 0) {
            arg0->f04.b.b2 = 1;
        }
        break;
    case 4:
        if (D_800c76b0.f19A78 & 0x20) {
            break;
        }
    case 5:
        arg0->f04.b.b2 = 6;
        arg0->f2C2 = 0x800;
        arg0->f2D2 = 1;
        D_800c76b0.f19A78 |= 0x20;
        arg0->f1E0 = 0x64;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f1E8 = 0x02000300;
        break;
    case 6:
        ovl17_80166cbc(arg0, 0, 0, 0);
        if (arg0->f2C <= arg0->f2C8) {
            arg0->f2C = arg0->f2C8;
            arg0->f04.b.b1 = 5;
            arg0->f04.h.h2 = 0;
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x400);
    ovl17_80167938(arg0);
}

void ovl17_80164010(Work_u11 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern s32 func_80040bb4(s32);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern void ovl17_80167938(void *);
    extern GlobalC76B0_u11 D_800c76b0;
    extern Chunk32 ovl17_D_80167d10[];

    s32 dist;
    Work_u11 *s1;
    s32 dx;
    s32 dz;

    dist = 9999;
    switch (*((u8 *)arg0 + 6)) {
    case 0:
        *((u8 *)arg0 + 6) = 1;
        if (arg0->f2CC & 1) {
            arg0->f1E0 = 0;
            arg0->f1E2 = 25;
        } else {
            arg0->f1E0 = 25;
            arg0->f1E2 = 0;
        }
        arg0->f1E4 = 0;
        arg0->f120 = ovl17_D_80167d10[1];
        arg0->f1E8 = 0x300;
    case 1:
        s1 = arg0->f2DC;
        if (s1 != NULL && *((u8 *)s1 + 4) != 7) {
            dx = arg0->f28 - s1->f28;
            dz = arg0->f30 - s1->f30;
            dist = func_80040bb4(dx * dx + dz * dz);
            if (s1->f2BE != 1) {
                dist = 9999;
            }
        }
        if (dist > 2500) {
            *((u8 *)arg0 + 6) = 2;
            arg0->f1E8 = 0x0E000300;
        }
        func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        func_80032bd8(arg0, 0, arg0->f2C2);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f2BE = 1;
            arg0->f2B6 = 0x800;
            if (arg0->f2CC & 1) {
                arg0->f66 = arg0->f64 + 0x800;
            } else {
                arg0->f66 += 0x800;
            }
            arg0->f68 = 0x800;
            arg0->f2CE = 150;
            arg0->f64 = 0;
            arg0->f1E0 = 1225;
            arg0->f2C -= 475;
            func_80032b5c(arg0, arg0->f2B6);
            arg0->f120 = ovl17_D_80167d10[0];
            *(s16 *)((u8 *)arg0 + 0x134) = 0;
            arg0->f4 = 0x01000000;
            arg0->f2D2 = 0;
            D_800c76b0.f19A78 &= ~0x20;
            arg0->f2C1 = 0;
        }
        break;
    }
    ovl17_80167938(arg0);
}

void ovl17_801642b0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);
    extern s32 func_80089d54();
    extern s32 ovl17_80166cbc();
    extern s32 ovl17_80167938();

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x1F4) = (func_80033604() & 0xF) + 0x1E;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0x12C;
        *(s16 *)((s8 *)arg0 + 0x1E2) = 0;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x04000300;
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x05000300;
        }
        break;
    case 2:
        ovl17_80166cbc(arg0, 0, 0, 0);
        func_80089d54(arg0, arg1, arg2, 0x400);
        if ((ovl17_80166d58(arg0, *(s16 *)((s8 *)arg0 + 0x2C2)) != 0)
            || (*(u8 *)((s8 *)arg0 + 0xD) != 0xFF)
            || (*(s32 *)((s8 *)arg0 + 0x1AC) & 1)) {
            *(u8 *)((s8 *)arg0 + 6) = 3;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x07000300;
        }
        if (ovl17_8016741c(arg0, 0x7D0, 0x10CC) != 0) {
            *(u8 *)((s8 *)arg0 + 6) = 3;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x07000300;
        }
        break;
    case 3:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            *(s8 *)((s8 *)arg0 + 5) = 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
            *(s8 *)((s8 *)arg0 + 0x2CD) = 0;
        }
        break;
    }
    ovl17_80167938(arg0);
}

void ovl17_80164444(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();
    extern s32 ovl17_80166c70();
    extern s32 ovl17_80166f84();

    s16 temp_v0;
    s32 var_s0;
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(u16 *)((s8 *)arg0 + 0x1F4) = 0x10;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x01000300;
    case 1:
        temp_v0 = ovl17_80166f84(arg0, 0x40);
        ovl17_80166c70(arg0, temp_v0);
        if (temp_v0 == 0 || --(*(s16 *)((s8 *)arg0 + 0x1F4)) == 0) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x0B000300;
            if ((*(u8 *)((s8 *)arg0 + 0x2D3) != 0 ? (u32)(*(s32 *)((s8 *)arg0 + 0x290) & 0x3FFFFFFF) : *(u32 *)((s8 *)arg0 + 0x28C)) < 0xBB8U) {
                var_s0 = 0x89;
            } else {
                var_s0 = 0x88;
            }
            ovl17_801671ec(arg0, var_s0, ovl17_801645e8(arg0));
        }
        func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            *(s8 *)((s8 *)arg0 + 5) = 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
            *(s8 *)((s8 *)arg0 + 0x2CD) = 0;
        }
        break;
    case 3:
        if (ovl17_80162c2c(arg0, arg1, arg2) != 0) {
            *(s8 *)((s8 *)arg0 + 5) = 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
            *(s8 *)((s8 *)arg0 + 0x2CD) = 0;
        }
        break;
    }
    func_80033648(arg0);
}
