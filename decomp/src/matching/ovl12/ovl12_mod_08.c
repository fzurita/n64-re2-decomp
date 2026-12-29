/* Merged Pure-C TU: ovl12/ovl12_mod_08 (21 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad6;
    u8 f7;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[0x12];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    u8 pad207[0xB8];
    u8 f2BF;
} Obj_ovl12_8016563c;
typedef struct {
    u8 pad0[1];
    u8 f1;
    u8 pad2[8];
    u8 fA;
} Sub2B4;
typedef struct {
    u8 pad0[5];
    s8 f5;
    s16 f6;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[0x82];
    u8 f26E;
    u8 pad26F[0x45];
    Sub2B4 sub;
    u8 pad2BF[0x4];
    u8 f2C3;
} Obj_ovl12_80165cd8;
typedef struct {
    u8 pad[0x1962];
    u8 f1962;
} S_800e76b0;

extern s32 ovl12_D_80166e7c;
extern s32 ovl12_D_80166e8c;
extern void (*ovl12_D_80166ea0[])(void *);
extern void (*ovl12_D_80166eec[])(void *);
extern void (*ovl12_D_80166f38[])(void *);
extern s32 ovl12_D_80166f48;
extern s32 D_800e1130;
extern S_800e76b0 D_800e76b0;
extern u8 ovl12_D_80166f50[];
extern s32 ovl12_D_80166f58;

extern s32 func_80033604(void);
extern s32 ovl12_80166980();
extern s32 ovl12_80164f14();
extern void ovl12_80165030(void *, s32, s32);
extern s32 ovl12_80164d5c();
extern s32 func_80033144(void *, void *);
extern void ovl12_80166ac8(s32, s32);
extern s32 func_80032bd8();
void ovl12_80165dd4(void *arg0);

void ovl12_80165300(void *arg0) {
    ((s32 (*)()) (&ovl12_D_80166e7c)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    ovl12_80166980(arg0, func_80033604() & 0xF, 0);
    ovl12_80166980(arg0, func_80033604() & 0xF, 0);
    ovl12_80166980(arg0, func_80033604() & 0xF, 5);
}

void ovl12_80165388(void *arg0) {
    extern s32 func_80077d18();

    s32 temp_s0;
    u8 temp_v1;
    void *temp_s1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (5)));
    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    if ((temp_v1 == 0xF) || (temp_v1 == 0x12)) {
        (*(u8 *)((s8 *)(temp_s1) + (7))) = (u8) ((*(u8 *)((s8 *)(temp_s1) + (7))) + 3);
        if (!(func_80033604() & 3)) {
            (*(u8 *)((s8 *)(temp_s1) + (7))) = (u8) ((*(u8 *)((s8 *)(temp_s1) + (7))) + 1);
            temp_s0 = func_80033604() & 0xF;
            ovl12_80166980(arg0, temp_s0, (func_80033604() & 1) | 2);
        }
    } else {
        (*(u8 *)((s8 *)(temp_s1) + (7))) = 1U;
        ovl12_80166980(arg0, 0, 0);
        func_80077d18(1, arg0);
    }
    if (((*(u8 *)((s8 *)(temp_s1) + (0xB))) & 0x7F) == 1) {
        if ((*(u8 *)((s8 *)(temp_s1) + (1))) != 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        } else {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        }
    } else {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x301;
        if (!((*(u8 *)((s8 *)(temp_s1) + (0xB))) & 0x40)) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x1EA))) << 8) + 0x12000000);
            func_80077d18(1, arg0);
            (*(u8 *)((s8 *)(temp_s1) + (0xB))) = (u8) ((*(u8 *)((s8 *)(temp_s1) + (0xB))) | 0x40);
        }
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
        (*(s8 *)((s8 *)(temp_s1) + (8))) = 1;
    }
    (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0;
}

void ovl12_801654c4(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        func_80032b5c(arg0, ((*(s16 *)((s8 *)(arg0) + (0x1F4))) + ((func_80033604() & 0xFF) * 2)) - 0x100);
        { s32 t = (func_80033604() & 0xFF) + 0xFF80; (*(u16 *)((s8 *)(arg0) + (0x66))) += t; }
    }
    ovl12_80164f14(arg0, arg1, arg2);
}

void ovl12_8016555c(void *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c();
    extern s32 func_80089d54();
    extern void ovl12_8016655c();

    u8 *p;

    p = (u8 *)arg0 + 0x2B4;
    if (p[8] == 0) {
        func_80032b5c(arg0, (*(s16 *)((s8 *)(arg0) + (0x1F4))));
        ovl12_8016655c(arg0, 0xA, 0);
        if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
            s32 r;
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            r = (func_80033604() & 0xFF) + 0xFF80;
            (*(s16 *)((s8 *)(arg0) + (0x66))) += r;
        }
    }
    if (func_80089d54(arg0, arg1, arg2, (*(s16 *)((s8 *)(arg0) + (0x1F6)))) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
        p[0xB] = (p[0xB] & 0xC0) | 2;
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = ((*(u8 *)((s8 *)(arg0) + (0x1EA))) << 8) + 0x12000000;
    }
}

void ovl12_8016563c(Obj_ovl12_8016563c *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);

    if (arg0->f206 == 0) {
        arg0->f206 = 1;
        if (arg0->f5 != 0xC) {
            arg0->f1E0 = 0x28;
            func_80032b5c(arg0, arg0->f1F4);
            { u32 c = 0xFF80; arg0->f66 += (func_80033604() & 0xFF) + c; }
        }
    }
    ovl12_80165030(arg0, arg1, arg2);
    if (arg0->f7 >= 2) {
        arg0->f2BF &= 0xBF;
    }
}

void ovl12_801656ec(void *arg0, s32 arg1, s32 arg2) {
    u32 var_s0;
    u8 temp_v0;

    temp_v0 = 2 - ((*(u8 *)((s8 *)(arg0) + (0x26E))) / 3);
    (*(u8 *)((s8 *)(arg0) + (0x2BB))) = temp_v0;
    var_s0 = 0;
    if (temp_v0) {
        do {
            var_s0 += 1;
            ovl12_80166980(arg0, func_80033604() & 0xF, 8);
        } while (var_s0 < (u8) (*(u8 *)((s8 *)(arg0) + (0x2BB))));
    }
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    ovl12_80164d5c(arg0, arg1, arg2);
}

void ovl12_8016579c(void *arg0, s32 arg1, s32 arg2) {
    u32 var_s0;
    u8 temp_v0;

    temp_v0 = 4 - ((*(u8 *)((s8 *)(arg0) + (0x26E))) / 3);
    (*(u8 *)((s8 *)(arg0) + (0x2BB))) = temp_v0;
    var_s0 = 0;
    if (temp_v0) {
        do {
            var_s0 += 1;
            ovl12_80166980(arg0, func_80033604() & 0xF, 8);
        } while (var_s0 < (u8) (*(u8 *)((s8 *)(arg0) + (0x2BB))));
    }
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
    ovl12_80164d5c(arg0, arg1, arg2);
}

void ovl12_80165858(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;

    temp_a1 = func_80033604() & 0xF;
    (*(s32 *)((s8 *)(((temp_a1 * 0x178) + (*(s32 *)((s8 *)(arg0) + (0x234))))) + (0x60))) = 0x3F2F;
    (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 1;
    ovl12_80166980(arg0, temp_a1, 9);
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    ovl12_80164d5c(arg0, arg1, arg2);
}

void ovl12_801658ec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 ovl12_80164d90();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl12_80164d90();
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 8;
        ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
        (*(u8 *)((s8 *)(arg0) + (0x207))) = 0U;
    }
    ovl12_80164d5c(arg0, arg1, arg2);
    (*(s8 *)((s8 *)(arg0) + (0x207))) += 1;
    if ((s8)((*(s8 *)((s8 *)(arg0) + (0x207))) % 3) == 0) {
        ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
        ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
    }
}

void ovl12_801659d8(void *arg0) {
    ((s32 (*)()) (&ovl12_D_80166e8c)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl12_80165a0c(void *arg0) {
    extern s32 ovl12_80164d90();

    if (((*(s32 *)(arg0)) & 0x18000000) && ((*(u8 *)((s8 *)(arg0) + (0x2B5))) == 0)) {
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = -0x8C;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0xF0;
    }
    ovl12_80164d90();
}

void ovl12_80165a5c(void *arg0, s32 arg1) {
    if (arg1 == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x1F4;
        (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x1F4;
        (*(s32 *)(arg0)) = ((*(s32 *)(arg0)) & 0xE7FFFFFF) | 0x04000000;
    } else {
        (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x3E8;
        (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x3E8;
        (*(s32 *)(arg0)) |= 0x0C000000;
    }
}

void ovl12_80165ab0(void *arg0) {
    ovl12_D_80166ea0[(*(u8 *)((u8 *)arg0 + 5)) - 1](arg0);
}

void ovl12_80165ae8(void *arg0) {
    if (*(u8 *)((u8 *)arg0 + 6) == 0) {
        ovl12_D_80166eec[*(u8 *)((u8 *)arg0 + 5) - 1](arg0);
    } else {
        ovl12_D_80166f38[*(u8 *)((u8 *)arg0 + 6)](arg0);
    }
}

void ovl12_80165b38(void *arg0, s32 arg1, s32 arg2) {
    extern void func_80035b84();
    extern void func_80077d18();
    extern void ovl12_80164d90();

    u8 temp_v0;

    func_80035b84();
    temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2BF))) & 0x3F;
    (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 0U;
    ovl12_80164d90(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0) {
        func_80077d18(7, arg0);
    }
    if (temp_v0 == 2) {
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    }
}

void ovl12_80165bb4(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80089d54();
    extern s32 ovl12_8016655c();

    if ((*(u8 *)((s8 *)(arg0) + (0x2BC))) == 0) {
        func_80032b5c(arg0, (*(s16 *)((s8 *)(arg0) + (0x1F4))));
        ovl12_8016655c(arg0, 0xA, 0);
    }
    if (func_80089d54(arg0, arg1, arg2, (*(s16 *)((s8 *)(arg0) + (0x1F6)))) != 0) {
        if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x1EA))) << 8) + 0x12000000);
            return;
        }
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    }
}

void ovl12_80165c5c(void *arg0) {
    ((s32 (*)()) (&ovl12_D_80166f48)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    ovl12_80166980(arg0, 3, 0);
    ovl12_80166980(arg0, 2, 0);
    ovl12_80166980(arg0, 2, (func_80033604() & 1) + 1);
}

void ovl12_80165cd8(Obj_ovl12_80165cd8 *arg0, s32 arg1, s32 arg2) {
    extern void func_80035b84(void *);
    extern void func_80089d54(void *, s32, s32, s32);

    Sub2B4 *sub = &arg0->sub;

    if (sub->f1 == 0 || sub->fA == 0 || !(func_80033604() & 5) || arg0->f26E >= 3) {
        arg0->f5 = 1;
        ovl12_80165b38(arg0, arg1, arg2);
        return;
    }
    func_80035b84(arg0);
    arg0->f6 = 0x100;
    ovl12_80165dd4(arg0);
    if (arg0->f2C3 == 0) {
        ovl12_80166ac8(0, func_80033144(arg0, &D_800e1130) & 0xFF);
    }
    *((s8 *)arg0 + 0x2BB) = 0x12;
    arg0->f1E8 = 0x11000700;
    func_80089d54(arg0, arg1, arg2, 0x200);
}

void ovl12_80165dd4(void *arg0) {
    u32 i;
    u8 *p;
    s32 flags;
    u16 rot;

    (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 1;
    for (i = 0; i < 7U; i++) {
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + ovl12_D_80166f50[i] * 0x178;
        flags = (*(s32 *)(p));
        if (D_800e76b0.f1962 & 8) {
            flags |= 0x4A;
        }
        (*(s32 *)(p)) = flags;
        rot = (*(u16 *)((s8 *)(arg0) + (0x66)));
        (*(s16 *)(p + 0x138)) = 0;
        (*(s16 *)(p + 0x134)) = 0x320;
        (*(s16 *)(p + 0x132)) = -0x96;
        (*(s16 *)(p + 0x136)) = 0xA;
        (*(s16 *)(p + 0x13C)) = -0x64;
        (*(s32 *)(p + 0x60)) = 0x101040;
        (*(u16 *)(p + 0x130)) = rot;
    }
}

void ovl12_80165e80(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    s32 temp_a0;
    s8 *temp_s1;

    temp_s1 = (s8 *)arg0 + 0x2B4;
    func_80032bd8(arg0, 0, 0);
    if (*(u8 *)(temp_s1 + 1) != 0) {
        if ((*(u8 *)((s8 *)arg0 + 7) == 0) && (*(u32 *)((s8 *)arg0 + 0x28C) < 0x578U)) {
            *(s16 *)((s8 *)arg0 + 0x1E0) = 0;
            *(u8 *)((s8 *)arg0 + 7) = 1;
        }
        *(u16 *)((s8 *)arg0 + 0x1E2) += 0x28;
        temp_a0 = *(s16 *)((s8 *)arg0 + 0x25E);
        if (*(s32 *)((s8 *)arg0 + 0x2C) >= temp_a0) {
            *(s32 *)((s8 *)arg0 + 0x2C) = temp_a0;
            *(u16 *)((s8 *)arg0 + 0x1E2) = 0;
            *(u8 *)(temp_s1 + 1) = 0;
            *(u8 *)((s8 *)arg0 + 7) = 0;
        }
        if (*(u8 *)((s8 *)arg0 + 0x1E9) != 3) {
            func_80089d54(arg0, arg1, arg2, 0x200);
        }
    } else if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
        if (*(u8 *)((s8 *)arg0 + 7) == 0) {
            *(u8 *)((s8 *)arg0 + 7) = 1;
            *(s32 *)((s8 *)arg0 + 0x1E8) = (*(u8 *)((s8 *)arg0 + 0x1EA) << 8) + 0x12000000;
            return;
        }
        *(s32 *)((s8 *)arg0 + 4) = 0x07000000;
    }
}

void ovl12_80165f9c(void *arg0) {
    ((s32 (*)()) (&ovl12_D_80166f58)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    ovl12_80166980(arg0, 3, 0);
    ovl12_80166980(arg0, 2, 0);
    ovl12_80166980(arg0, 2, (func_80033604() & 1) + 1);
}
