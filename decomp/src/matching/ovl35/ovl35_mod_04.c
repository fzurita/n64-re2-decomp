/* Merged Pure-C TU: ovl35/ovl35_mod_04 (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x21962];
    u8 f21962;
} GState;
typedef struct {
    u32 f00;
    u8 pad04[0x5C];
    u32 f60;
    u8 pad64[0xC0];
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[0x6];
    u16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    s16 f13C;
    u8 pad13E[0x3A];
} Part;
typedef struct {
    u8 pad0[0x5];
    u8 f05;
    u8 f06;
    u8 pad7[0x5F];
    u16 f66;
    u8 pad68[0x1CC];
    Part *f234;
    u8 pad238[0x36];
    u8 f26E;
} Work;
typedef struct M2cAutoStruct_ovl35_80165898_arg0 {
    s32 f_0x0;
    u8 pad_0[0x1];
    u8 f_0x5;
} M2cAutoStruct_ovl35_80165898_arg0;
typedef struct {
    u8 pad[0x19A78];
    u16 unk19A78;
} S_800c76b0;
typedef struct {
    u32 f0;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f4;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[0x1BC];
    s32 f1E8;
    u8 pad1EC[0x70];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u9;

extern s32 ovl35_D_8016683c;
extern u8 ovl35_D_80166848[];
extern s32 ovl35_D_8016684c;

extern void func_800341dc();
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80077adc(s32, void *);
extern s32 func_80040e58();
extern s32 ovl35_80165ea0();
void ovl35_801658f4(void *arg0);

void ovl35_801652c8(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x07000F00;
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x25E)));
    }
    if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    }
}

void ovl35_80165328(Work *arg0, s32 arg1, s32 arg2) {
    extern void ovl35_801651c0(Work *, s32, s32);
    extern void ovl35_80166270(Work *, s32, s32);
    extern void ovl35_801663a4(Work *, s32, s32);
    extern GState D_800c76b0;
    extern void (*ovl35_D_80166830[])(Work *, s32, s32);

    u32 i;
    u32 id = arg0->f05;
    Part *base;
    Part *p;

    if (arg0->f06 == 0) {
        if (id == 9) {
            ovl35_80166270(arg0, 0, 4);
        }
        ovl35_80166270(arg0, 2, 1);
        if (arg0->f26E < 3 || id != 9) {
            if (id == 9 || id == 0x11 || id == 0x13) {
                for (i = 0; i < 13; i++) {
                    p = &arg0->f234[i];
                    p->f60 = 0x502040;
                }
                ovl35_80166270(arg0, 0, 13);
            }
            base = arg0->f234;
            p = &base[2];
            if (D_800c76b0.f21962 & 8) {
                u16 rot_y;
                base[2].f00 |= 0x44A;
                rot_y = arg0->f66;
                p->f134 = -0x1E;
                p->f132 = -0x14;
                p->f136 = 2;
                p->f13C = -5;
                p->f138 = 0;
                p->f60 = 0x101010;
                p->f124 = 0xC00;
                p->f126 = 0xC00;
                p->f128 = 0xC00;
                p->f130 = rot_y;
            }
            for (i = 14; i < 18; i++) {
                ovl35_801663a4(arg0, 1, i);
                ovl35_801663a4(arg0, 12, i);
            }
        }
        ovl35_801651c0(arg0, arg1, arg2);
        return;
    }
    ovl35_D_80166830[arg0->f06](arg0, arg1, arg2);
}

void ovl35_801654f8(void *arg0) {
    ((s32 (*)()) (&ovl35_D_8016683c)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl35_8016552c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 ovl35_801651c0();
    extern s32 ovl35_801663a4();

    s32 var_v1;
    u32 var_s0;
    s32 col;

    if ((*(u8 *)((s8 *)(arg0) + (0x2BD))) & 1) {
        var_s0 = 0;
        do {
            var_s0 += 1;
            ovl35_801663a4(arg0, 4, func_80033604() & 7);
            ovl35_801663a4(arg0, 3, func_80033604() & 7);
        } while (var_s0 < 4U);
    }
    var_s0 = 0;
    do {
        ovl35_801663a4(arg0, 4, var_s0 + 0xC);
        var_s0 += 1;
    } while (var_s0 < 4U);
    var_s0 = 0;
    col = 0x3F3F3F;
    var_v1 = 0;
    do {
        var_s0 += 1;
        (*(s32 *)((s8 *)(((*(s32 *)((s8 *)(arg0) + (0x234))) + var_v1)) + (0x60))) = col;
        var_v1 += 0x178;
    } while (var_s0 < 0xDU);
    ovl35_801651c0(arg0, arg1, arg2);
}

void ovl35_80165618(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);
    extern void ovl35_801651c0();
    extern void ovl35_801663a4();
    extern void (*ovl35_D_80166830[])(void *, s32, s32);

    u32 i;
    u8 *p;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl35_801663a4(arg0, 8, func_80033604() & 3);
        ovl35_801663a4(arg0, 8, (func_80033604() & 3) | 4);
        ovl35_801663a4(arg0, 9, func_80033604() & 3);
        ovl35_801663a4(arg0, 9, (func_80033604() & 3) | 4);
        for (i = 0; i < 13; i++) {
            p = (*(u8 **)((s8 *)(arg0) + (0x234))) + i * 0x178;
            (*(s32 *)(p + 0x60)) = 0x301040;
            (*(s16 *)(p + 0x124)) = 0x1000;
            (*(s16 *)(p + 0x126)) = 0x1000;
            (*(s16 *)(p + 0x128)) = 0x1000;
            (*(s32 *)(p)) |= 0x400;
        }
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x178;
        (*(s32 *)(p)) |= 0x10;
        (*(s16 *)(p + 0x130)) = 0;
        (*(s16 *)(p + 0x132)) = 0;
        (*(s16 *)(p + 0x136)) = 0x1E;
        (*(s8 *)(p + 0x134)) = 0x1E;
        (*(s8 *)(p + 0x135)) = 0x1E;
        ovl35_801651c0(arg0, arg1, arg2, p);
    } else {
        ovl35_D_80166830[(*(u8 *)((s8 *)(arg0) + (6)))](arg0, arg1, arg2);
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2BD))) != 0) {
        for (i = 3; i < 7; i++) {
            p = (*(u8 **)((s8 *)(arg0) + (0x234))) + i * 0x178;
            if ((*(s16 *)(p + 0x124)) >= 0xC01) {
                (*(s16 *)(p + 0x124)) -= 0x40;
                (*(u16 *)(p + 0x126)) -= 0x40;
                (*(u16 *)(p + 0x128)) -= 0x40;
            }
        }
    }
}

s32 ovl35_801657d0(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 ovl35_801651c0();
    extern s32 ovl35_80166270();
    extern s32 ovl35_D_80166830;

    u32 var_a0;
    u8 *p;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl35_80166270(arg0, 2, 0xB);
        (*(s8 *)((s8 *)(arg0) + (0x2CF))) = 0x2D;
        for (var_a0 = 0; var_a0 < 0xDU; var_a0++) {
            p = (*(u8 **)((s8 *)(arg0) + (0x234))) + var_a0 * 0x178;
            (*(s32 *)(p + 0x60)) = 0x3F3F4F;
        }
        return ovl35_801651c0(arg0, arg1, arg2);
    }
    return ((s32 (*)(s32, s32, s32)) (&ovl35_D_80166830)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
}

void ovl35_80165890(void) {

}

void ovl35_80165898(M2cAutoStruct_ovl35_80165898_arg0 *arg0) {
    extern S_800c76b0 D_800c76b0;

    if (arg0->f_0x5 == 0) {
        arg0->f_0x5 = 1U;
        arg0->f_0x0 |= 0x42;
        D_800c76b0.unk19A78 &= 0xFFDF;
    }
    ovl35_801658f4(arg0);
}

void ovl35_801658f4(void *arg0) {
    void *temp_s0 = *(void **)((u8 *)arg0 + 0x208);
    switch (*(u8 *)((u8 *)arg0 + 0x2CD)) {
    case 0:
        (*(u8 *)((u8 *)arg0 + 0x2CD)) = 1;
        func_800341dc(temp_s0, 0xAF4FAF00);
        (*(u8 *)((u8 *)arg0 + 0x207)) = 0x5A;
    case 1:
        (*(u16 *)((u8 *)temp_s0 + 4)) += 0xA;
        (*(u16 *)((u8 *)temp_s0 + 6)) += 0xE;
        (*(s8 *)((u8 *)arg0 + 0x207)) -= 1;
        if ((*(s8 *)((u8 *)arg0 + 0x207)) == 0) {
            (*(u8 *)((u8 *)arg0 + 0x2CD)) = 2;
        }
        break;
    case 2:
        break;
    }
}

void ovl35_8016598c(Work_u9 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern void ovl35_80166270(void *, u32, s32);

    switch (arg0->f4.b.b1) {
    case 0:
        arg0->f4.b.b1 = 1;
        arg0->f1E8 = 0x01000F00;
        arg0->f25C |= 1;
        func_80052bd0(10, 0);
        func_80052c6c(30, 150, 0);
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f4.b.b1 = 2;
            arg0->f1E8 = 0x02000F00;
        }
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x100);
        if ((func_80033604() & 7) == 0) {
            ovl35_80166270(arg0, ovl35_D_80166848[func_80033604() & 3], 2);
            func_80052bd0((func_80033604() & 3) + 3, func_80033604() & 3);
            func_80052c6c((func_80033604() & 3) + 2, 250, func_80033604() & 3);
            func_80052bd0((func_80033604() & 3) + 3, (func_80033604() & 3) + 3);
            func_80052c6c((func_80033604() & 3) + 2, 250, (func_80033604() & 3) + 3);
        }
        break;
    case 3:
        arg0->f4.b.b1 = 4;
        arg0->f1E8 = 0x03000F00;
        func_80052c6c(3, 120, 0);
        func_80052c6c(10, 120, 0);
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f4.w = 0x01000000;
            arg0->f25C &= 0xFE;
            arg0->f26F &= 0x7F;
            arg0->f0 &= ~0x42;
        }
        break;
    }
    if (arg0->f4.b.b2 != 0) {
        arg0->f4.b.b2 = 0;
        func_80077adc(0x04020001, &arg0->f28);
    }
}

void ovl35_80165bd0(void *arg0, s32 arg1, s16 arg2, s16 arg3) {
    void *temp_s0;

    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + ((arg1 & 0x3F) * 0x178);
    if (!(arg1 & 0x40)) {
        (*(s16 *)((s8 *)(temp_s0) + (0x58))) = (s16) -arg2;
        (*(s16 *)((s8 *)(temp_s0) + (0x5A))) = (s16) -arg3;
        func_80040e58((unsigned char *)(temp_s0) + 0x58, (unsigned char *)(temp_s0) + 8);
    }
    if (!(arg1 & 0x80)) {
        temp_s0 = (unsigned char *)(temp_s0) + 0x2F0;
        (*(s16 *)((s8 *)(temp_s0) + (0x58))) = arg2;
        (*(s16 *)((s8 *)(temp_s0) + (0x5A))) = arg3;
        func_80040e58((unsigned char *)(temp_s0) + 0x58, (unsigned char *)(temp_s0) + 8);
    }
}

void ovl35_80165c74(s32 arg0) {
    extern s32 func_80033604();
    extern s32 ovl35_801663a4();

    u8 *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x2B4;
    if (temp_s0[0x18] != 0) {
        temp_s0[0x18]--;
        if ((temp_s0[9] & 1) && (temp_s0[0x18] & 1)) {
            ovl35_801663a4(arg0, 3, func_80033604() & 7);
        }
    }
    if (temp_s0[9] & 0x80) {
        ((s32 (*)(s32, void *)) (&ovl35_D_8016684c)[temp_s0[6]])(arg0, temp_s0);
    }
}

void ovl35_80165d10(s32 arg0, void *arg1) {
    u8 temp_v0;

    if ((*(u8 *)((s8 *)(arg1) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg1) + (1))) = 0xCU;
    }
    ovl35_80165ea0(arg0, arg1);
    temp_v0 = (*(u8 *)((s8 *)(arg1) + (1))) - 1;
    (*(u8 *)((s8 *)(arg1) + (1))) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        (*(u8 *)((s8 *)(arg1) + (9))) = (u8) ((*(u8 *)((s8 *)(arg1) + (9))) & 0x7F);
    }
    ovl35_80165bd0(arg0, 3, (*(s16 *)((s8 *)(arg1) + (2))), 0);
    ovl35_80165bd0(arg0, 4, (*(s16 *)((s8 *)(arg1) + (4))), 0);
}

void ovl35_80165da0(s32 arg0, void *arg1) {
    ovl35_80165ea0();
    ovl35_80165bd0(arg0, 3, (*(s16 *)((s8 *)(arg1) + (2))), 0);
    ovl35_80165bd0(arg0, 4, (*(s16 *)((s8 *)(arg1) + (4))), 0);
}

void ovl35_80165df8(s32 arg0, void *arg1) {
    if ((*(u8 *)((s8 *)(arg1) + (7))) == 0) {
        (*(s8 *)((s8 *)(arg1) + (1))) = 0;
    }
    ovl35_80165ea0(arg0, arg1);
    if ((*(s8 *)((s8 *)(arg1) + (1))) == 0) {
        if ((*(u8 *)((s8 *)(arg1) + (7))) == 2) {
            (*(s8 *)((s8 *)(arg1) + (1))) = 1;
        }
    } else if ((*(u8 *)((s8 *)(arg1) + (7))) == 1) {
        (*(u8 *)((s8 *)(arg1) + (9))) = (u8) ((*(u8 *)((s8 *)(arg1) + (9))) & 0x7F);
    }
    ovl35_80165bd0(arg0, 0x83, (*(s16 *)((s8 *)(arg1) + (2))), 0);
    ovl35_80165bd0(arg0, 0x84, (*(s16 *)((s8 *)(arg1) + (4))), 0);
}
