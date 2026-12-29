/* Merged Pure-C TU: ovl12/ovl12_mod_07 (20 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s32 f0;
    u8 pad4[2];
    s16 f6;
    u8 pad8[0x1D8];
    s16 f1E0;
    u8 pad1E2[0x12];
    u16 f1F4;
    u8 pad1F6[0x66];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x45];
    s8 f2B5;
    u8 pad2B6[0x14];
    s8 f2CA;
} Arg0;
typedef struct {
    u8 pad[0x19C22];
    u8 f19C22;
} S_800c76b0;
typedef struct {
    u8 pad[0x19AE6];
    u16 f19AE6;
} S_800c76b0_u15;
typedef struct {
    u8 pad0[1];
    u8 f1;
    u8 pad2[5];
    s8 f7;
    s8 f8;
    u8 pad9[2];
    u8 fB;
    u8 padC[9];
    u8 f15;
} SubWork;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    s16 f6;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[8];
    u16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x64];
    u8 f25C;
    u8 pad25D[0x57];
    SubWork sub;
} Work;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f4;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x176];
    u16 f1AA;
    u8 pad1AC[0x3C];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x77];
    u8 f26F;
    u8 pad270[0x4C];
    u8 f2BC;
    u8 pad2BD[2];
    u8 f2BF;
    u8 pad2C0[3];
    u8 f2C3;
    u8 pad2C4[5];
    u8 f2C9;
} Work_u17;
typedef struct {
    u8 pad[0x19D3C];
    Work_u17 *f19D3C;
} S_800c76b0_u17;
typedef struct {
    u8 pad[0x19A3C];
    s32 f19A3C;
} GlobalC76B0;
typedef struct {
    s32 f0;
    u8 pad4[3];
    u8 f7;
    u8 pad8[0x1E5];
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
    s16 f1F2;
    u8 pad1F4[0x7B];
    u8 f26F;
} Obj_ovl12_80165234;

extern u8 ovl12_D_80166ddc[];
extern u8 ovl12_D_80166c88[];
extern s32 ovl12_D_80166de4;
extern s32 ovl12_D_80166df0;
extern s32 ovl12_D_80166e00;
extern s32 ovl12_D_80166e0c[];
extern s32 ovl12_D_80166e58;
extern u16 ovl12_D_80166e6c[];
extern Work_u17 D_800e1130;
extern u16 ovl12_D_80166c98[];
extern u16 ovl12_D_80166cb8[];

extern s32 func_800334c8();
extern s32 func_80033648();
extern s32 ovl12_80166590();
extern s32 ovl12_801664d8();
extern s32 ovl12_80162f54();
extern s32 ovl12_80163060();
extern s32 ovl12_8016313c();
extern s32 func_80032bd8();
extern s32 ovl12_80165300();
extern void ovl12_80165388(void *, s32, s32);
extern void ovl12_80166980(void *, s32, s32);
extern s32 func_80032e74(void *, s32, s32, s32);
extern void ovl12_8016655c(void *, s32, s32);

void ovl12_801643d0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80033604();
    extern s32 func_80089d54();

    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((ovl12_D_80166ddc[func_80033604() & 7] << 0x18) + 0xF00);
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        (*(u8 *)((s8 *)(arg0) + (0x206))) = (u8) ((func_80033604() & 3) + 1);
        
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x206))) - 1;
            (*(u8 *)((s8 *)(arg0) + (0x206))) = temp_v0;
            if ((temp_v0 << 0x18) == 0) {
                (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
            } else {
                (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((ovl12_D_80166ddc[func_80033604() & 7] << 0x18) + 0xF00);
            }
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x1E8))) == 0xB) {
            func_80032b5c(arg0, 0);
        }
        break;
    }
    func_80033648(arg0);
}

void ovl12_80164530(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80033604();
    extern s32 func_80089d54();

    u16 temp_v0;
    u16 temp_v1_2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0xF0;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = ovl12_D_80166c88[func_80033604() & 7];
        {
            s32 r = func_80033604();
            s16 v = -0x7F;
            if (r & 1) {
                v = 0x7F;
            }
            (*(s16 *)((s8 *)(arg0) + (0x1F6))) = v;
        }
        if (func_80033604() & 1) {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) = (u16) -(s32) (*(u16 *)((s8 *)(arg0) + (0x1F6)));
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;

    case 1:
        (*(u16 *)((s8 *)(arg0) + (0x66))) += (*(u16 *)((s8 *)(arg0) + (0x1F6)));
        temp_v1_2 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v1_2;
        if ((temp_v1_2 << 0x10) == 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
        }
        break;
    case 2:
        temp_v0 = ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(u16 *)((s8 *)(arg0) + (0x1F6)))) & 0xFFF;
        (*(u16 *)((s8 *)(arg0) + (0x66))) = temp_v0;
        if ((u32) (temp_v0 - 0x780) < 0x101U) {
            if ((0x1B68 >> (func_80033604() & 0xF)) & 1) {
                (*(s8 *)((s8 *)(arg0) + (5))) = 0xF;
                (*(s16 *)((s8 *)(arg0) + (6))) = 1;
            } else {
                (*(u8 *)((s8 *)(arg0) + (7))) = 3U;
                (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0U;
            }
        }
        break;
    case 3:
        if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
        break;
    }
    func_80032b5c(arg0, 0);
    ovl12_80166590(arg0, (s16) (*(u16 *)((s8 *)(arg0) + (0x1F6))));
    func_80089d54(arg0, arg1, arg2, 0x100);
}

void ovl12_801646e4(void *arg0) {
    ((s32 (*)()) (&ovl12_D_80166de4)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    ovl12_801664d8(arg0);
}

void ovl12_8016472c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80077d18();
    extern s32 func_80089d54();

    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case 0:
        (*(s8 *)((s8 *)(arg0) + (0x2B5))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        return;
    case 1:
        (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
        ovl12_80162f54(arg0, 0x41, -0x140);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
        
    case 2:
        func_80032b5c(arg0, 0);
        func_80089d54(arg0, arg1, arg2, 0x200);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x118;
            (*(s8 *)((s8 *)(arg0) + (0x2B5))) = 1;
            func_80077d18(3, arg0);
        }
        return;
    }
}

s32 ovl12_80164838(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    s32 var_v0;

    (*(s8 *)((s8 *)(arg0) + (0x2C8))) = 1;
    var_v0 = ovl12_80163060(arg0, arg1, arg2);
    if (var_v0 < 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x15000F00;
        var_v0 = func_80089d54(arg0, arg1, arg2, 0x100);
    }
    return var_v0;
}

void ovl12_801648a8(void *arg0) {
    if (ovl12_8016313c() != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2B9))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2C8))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
}

void ovl12_801648f0(void *arg0) {
    ((s32 (*)()) (&ovl12_D_80166df0)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    ovl12_801664d8(arg0);
}

void ovl12_80164938(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    (*(s8 *)((s8 *)(arg0) + (0x2C8))) = 1;
    if (ovl12_80163060() < 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x15000F00;
        func_80089d54(arg0, arg1, arg2, 0x100);
    }
    if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x16000F00;
        func_80089d54(arg0, arg1, arg2, 0x100);
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x270))) = 1;
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = (u16) -((s32) ((*(u16 *)((s8 *)(arg0) + (0x1E0))) << 0x10) >> 0x11);
    }
}

void ovl12_801649fc(void *arg0) {
    if (ovl12_8016313c() != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 0xD;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
}

void ovl12_80164a40(s32 arg0, s32 arg1, s32 arg2) {
    extern f32 func_80077d18();
    extern s32 func_80089d54();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        func_80032bd8(arg0, 0x800, 0);
        (*(u16 *)((s8 *)(arg0) + (0x1E2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x28);
        if ((*(s32 *)((s8 *)(arg0) + (0x2C))) >= (*(s16 *)((s8 *)(arg0) + (0x25E)))) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            (*(s8 *)((s8 *)(arg0) + (0x2B5))) = 0;
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x25E)));
            (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x04000000);
            func_80077d18(0xA, arg0);
        }
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x1E9))) < 0x11U) {
            func_80089d54(arg0, arg1, arg2, 0x100);
        } else {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
        }
    } else if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 0xD;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) < 0x400) {
        (*(u16 *)((s8 *)(arg0) + (0x66))) += 0x100;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) += 0x100;
    }
}

void ovl12_80164b70(void *arg0) {
    ((s32 (*)()) (&ovl12_D_80166e00)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl12_80164ba4(Arg0 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern f32 func_80077d18();
    extern s32 func_80089d54();

    u16 temp_v0;

    if (!((*(u8 *)((s8 *)(arg0) + (7))) & 0xF)) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        ovl12_80162f54(arg0, 0x41, -0x140);
        arg0->f2CA = 0;
        arg0->f26F |= 0x80;
        arg0->f25C &= 0xFD;
        arg0->f0 |= 8;
    }
    func_80032b5c(arg0, 0);
    func_80089d54(arg0, arg1, arg2, 0x200);
    temp_v0 = arg0->f1F4 - 1;
    arg0->f1F4 = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        arg0->f6 = 0x100;
        arg0->f1E0 = 0x118;
        arg0->f2B5 = 1;
        func_80077d18(3, arg0);
    }
}

void ovl12_80164c7c(void *arg0) {
    extern S_800c76b0 D_800c76b0;

    if (((*(s32 *)((s8 *)(arg0) + (0x2C))) + (*(s16 *)((s8 *)(arg0) + (0x134)))) <= (*(s32 *)((s8 *)(arg0) + (0x2C)))) {
        (*(s32 *)(arg0)) &= ~8;
    }
    if (ovl12_8016313c(arg0) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2B9))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2C8))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) &= 0x7F;
        (*(u8 *)((s8 *)(arg0) + (0x1A2))) = D_800c76b0.f19C22;
    }
}

void ovl12_80164d08(void *arg0) {
    if (!((*(u8 *)((s8 *)(arg0) + (0x2BF))) & 0x80)) {
        ((s32 (*)()) (ovl12_D_80166e0c)[(*(u8 *)((s8 *)(arg0) + (5))) - 1])();
        return;
    }
    ovl12_80165300();
}

void ovl12_80164d5c(void *arg0) {
    ((s32 (*)()) (&ovl12_D_80166e58)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl12_80164d90(Work *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80077d18(s32, void *);
    extern void func_80089d54(void *, s32, s32, s32);
    extern void ovl12_80165a5c(void *, s32);
    extern S_800c76b0_u15 D_800c76b0;

    SubWork *sub = &arg0->sub;

    arg0->f1F4 = (D_800c76b0.f19AE6 & 0xFFF) - (arg0->f66 & 0xFFF);
    arg0->f1F4 += ovl12_D_80166e6c[func_80033604() & 7];
    arg0->f25C |= 2;
    arg0->f1AA &= 0xDFFF;
    if (arg0->f4 == 2) {
        func_80077d18(1, arg0);
    }
    if (sub->fB != 0 && sub->f15 == 0) {
        sub->fB |= 0x80;
        ovl12_80165388(arg0, arg1, arg2);
        return;
    }
    if (sub->f1 != 0) {
        arg0->f6 = 0x100;
        arg0->f1E0 >>= 1;
    } else {
        arg0->f6 = 0x200;
        arg0->f1E0 = 0xF0;
        ovl12_80165a5c(arg0, 0);
    }
    sub->f8 = 0;
    arg0->f1E8 = 0x11000700;
    *((s8 *)arg0 + 0x2BF) = 1;
    arg0->f1F6 = 0x200;
    func_80089d54(arg0, arg1, arg2, 0x200);
    sub->f7 = 1;
    ovl12_80166980(arg0, 0, 0);
}

void ovl12_80164f14(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);
    extern f32 func_80077d18();
    extern s32 func_80089d54();
    extern s32 ovl12_80165a5c();

    s32 temp_a2;
    s16 var_v0;
    s8 *temp_s1;

    temp_s1 = (s8 *)arg0 + 0x2B4;
    func_80032bd8(arg0, *(s16 *)((s8 *)arg0 + 0x1F4), 0);
    *(u16 *)((s8 *)arg0 + 0x1E2) += 0x28;
    temp_a2 = *(s16 *)((s8 *)arg0 + 0x25E);
    if (*(s32 *)((s8 *)arg0 + 0x2C) >= temp_a2) {
        *(s16 *)((s8 *)arg0 + 0x1F6) = 0x200;
        *(s32 *)((s8 *)arg0 + 0x2C) = temp_a2;
        *(s8 *)(temp_s1 + 1) = 0;
        *(s8 *)(temp_s1 + 8) = 1;
        ovl12_80165a5c(arg0, 0);
        if (((0x404 >> (func_80033604() & 0xF)) & 1)
            && !(*(u8 *)(temp_s1 + 0xB) & 0x80)
            && (*(s16 *)((s8 *)arg0 + 0x1F2) >= 0)
            && (*(u8 *)(temp_s1 + 0x15) == 0)) {
            func_80077d18(0xA, arg0);
            var_v0 = 0x300;
        } else {
            func_80077d18(0xB, arg0);
            var_v0 = 0x200;
        }
        *(s16 *)((s8 *)arg0 + 6) = var_v0;
    }
    if (*(u8 *)((s8 *)arg0 + 0x1E9) != 3) {
        func_80089d54(arg0, arg1, arg2, 0x200);
    }
}

void ovl12_80165030(Work_u17 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern void ovl12_80165a5c(void *, s32);
    extern S_800c76b0_u17 D_800c76b0;

    Work_u17 *pl;

    if (arg0->f2C3 != 0) {
        pl = D_800c76b0.f19D3C;
    } else {
        pl = &D_800e1130;
    }
    if (arg0->f2BC == 0) {
        func_80032b5c(arg0, arg0->f1F4);
        ovl12_8016655c(arg0, 10, 0);
    }
    if (func_80089d54(arg0, arg1, arg2, arg0->f1F6) != 0) {
        switch (arg0->f4.b.b3) {
        case 0:
            arg0->f4.b.b3 = 1;
            arg0->f2BF = (arg0->f2BF & 0xC0) | 2;
            arg0->f1E8.w = (arg0->f1E8.b.b2 << 8) + 0x12000000;
            break;
        case 1:
            arg0->f4.b.b3 = 2;
            arg0->f1E8.w = 0x07000F00;
            arg0->f1F6 = 0x100;
            break;
        case 2:
            ovl12_80165a5c(arg0, 1);
            arg0->f1AA &= 0xDFFF;
            arg0->f2BF = 0;
            arg0->f26F &= 0x7F;
            if (arg0->f2C9 != 0) {
                arg0->f4.w = 0x010D0100;
            } else if (func_80032e74(arg0, pl->f28, pl->f30, 0x200) != 0) {
                arg0->f4.w = 0x01060000;
            } else {
                arg0->f4.w = 0x01050000;
            }
            break;
        }
    }
}

s32 ovl12_801651c0(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();
    extern s32 ovl12_80165a5c();

    s32 var_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x160F0300;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
    var_v0 = func_80089d54(arg0, arg1, arg2, 0x400);
    if (var_v0 != 0) {
        ovl12_80165a5c(arg0, 1);
        var_v0 = 0x01020000;
        (*(s8 *)((s8 *)(arg0) + (0x2BF))) = 0;
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
    }
    return var_v0;
}

void ovl12_80165234(Obj_ovl12_80165234 *arg0) {
    extern s32 func_80033604(void);
    extern GlobalC76B0 D_800c76b0;

    s32 r;

    if (arg0->f7 == 0) {
        arg0->f7 = 1;
        r = func_80033604() & 3;
        { s32 val;
        if (D_800c76b0.f19A3C & 0x20) val = ovl12_D_80166cb8[func_80033604() & 0xF] + r;
        else val = ovl12_D_80166c98[func_80033604() & 0xF] + r;
        arg0->f1F2 = val; }
        arg0->f1EF = 0xD;
        arg0->f1EE = 0xD;
        arg0->f1ED = 0xD;
        arg0->f0 &= 0xE3FFFFFF;
        arg0->f26F |= 0x80;
    }
}
