/* Merged Pure-C TU: ovl34/ovl34_mod_01 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x19A60];
    s32 f19A60;
} S_800c76b0;
typedef struct {
    u8 pad0[0x18298];
    void *f18298[0x40];
    void *f18398[0x40];
} S_800c76b0_u2;
typedef struct { u8 pad[5]; u8 unk5; } Work;
typedef struct {
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
} S_800c76b0_u6;
typedef struct {
    u8 pad0[0x19AA8];
    s32 unk19AA8;
    s32 unk19AAC;
    s32 unk19AB0;
} S_800c76b0_u8;
typedef struct {
    u8 pad00[4];
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x1BC];
    s32 f1E8;
    u8 pad1EC[0x70];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u4;
typedef struct {
    u8 pad00[0x19A5C];
    u32 f19A5C;
} GState;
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
    u16 pad1E2;
    s16 f1E4;
    u16 pad1E6;
    s32 f1E8;
    u8 pad1EC[0x70];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u6;

extern s32 D_800e1158;
extern void (*ovl34_D_801625f0[])(void *, s32, s32);
extern s32 ovl34_D_80162610;
extern s32 ovl34_D_80162618;
extern s32 ovl34_D_80162620;
extern s32 ovl34_D_80162628_b;
extern void (*ovl34_D_801628b0[][9])(void *, s32, s32, u8);
extern s32 ovl34_D_80162b14;
extern s32 ovl34_D_80162b1c;

extern void func_8004db5c();
extern void func_8004dcb8();
extern void func_800653d0();
extern void func_800339dc();
extern s32 func_80032e74();
extern void func_800334c8(Work_u4 *, s32, s32, s32);
extern void func_80077adc(s32, void *);
void ovl34_80162290(void *arg0);
void ovl34_80162568(void *arg0);

void ovl34_80161cf0(void *arg0) {
    extern S_800c76b0 D_800c76b0;

    s32 pad[2];
    u8 temp_v1;

    func_800653d0(arg0, &D_800e1158, 0, 0);
    if (!(D_800c76b0.f19A60 & 0x20000000)) {
        temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x26F)));
        if (temp_v1 & 0x7F) {
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) (temp_v1 - 1);
        }
        ovl34_D_801625f0[(*(u8 *)((s8 *)(arg0) + (4)))](arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))));
        func_8004db5c(arg0);
        func_8004dcb8(arg0, 0x400);
    }
}

void ovl34_80161d9c(void) {

}

void ovl34_80161da4(void *arg0) {
    extern S_800c76b0_u2 D_800c76b0;

    s32 pad[2];

    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    (*(s16 *)((s8 *)(arg0) + (0x1F2))) = 0xC8;
    (*(s8 *)((s8 *)(arg0) + (0x1ED))) = -0x7E;
    (*(s8 *)((s8 *)(arg0) + (0x1EE))) = -0x7E;
    (*(s8 *)((s8 *)(arg0) + (0x1EF))) = -0x7E;
    (*(s32 *)((s8 *)(arg0) + (0x284))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x5DC;
    (*(s16 *)((s8 *)(arg0) + (0x136))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x138))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x5DC;
    (*(s16 *)((s8 *)(arg0) + (0x12C))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x12E))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x28A))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x26C))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x268))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x264))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x26F))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x130))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x132))) = 0;
    (*(s32 *)(arg0)) |= 0x0C000000;
    func_800339dc((unsigned char *)(arg0) + 0x208, 0, 0x02BC0320, 0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x4C);
    D_800c76b0.f18298[(*(u8 *)((s8 *)(arg0) + (8))) - 0x10] = &ovl34_80162290;
    D_800c76b0.f18398[(*(u8 *)((s8 *)(arg0) + (8))) - 0x10] = &ovl34_80162568;
    (*(s32 *)(arg0)) |= 4;
}

void ovl34_80161ebc(void *arg0) {
    ((s32 (*)()) (&ovl34_D_80162610)[(*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x3F])();
}

void ovl34_80161ef4(Work *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(Work *)) (&ovl34_D_80162618)[arg0->unk5])(arg0);
    ((s32 (*)(Work *, s32, s32)) (&ovl34_D_80162620)[arg0->unk5])(arg0, arg1, arg2);
}

void ovl34_80161f70(Work *arg0, s32 arg1, s32 arg2) {
    extern s32 ovl34_D_80162628;

    ((s32 (*)(Work *)) (&ovl34_D_80162628)[arg0->unk5])(arg0);
    ((s32 (*)(Work *, s32, s32)) (&ovl34_D_80162628_b)[arg0->unk5])(arg0, arg1, arg2);
}

void ovl34_80161fec(void *arg0) {
    extern S_800c76b0_u6 D_800c76b0;

    func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x400);
    func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x320);
    *(s8 *)((u8 *)arg0 + 5) = 1;
}

s32 ovl34_80162054(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
        
    case 1:
        return func_80089d54(arg0, arg1, arg2, 0x200);
    default:
        return 1;
    }
}

void ovl34_801620a8(s32 arg0) {
    extern S_800c76b0_u8 D_800c76b0;

    s32 pad[14];
    func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x5F4);
    func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x338);
    func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x400);
}

void ovl34_8016211c(void) {

}

void ovl34_80162124(void) {

}

void ovl34_8016212c(void) {

}

void ovl34_80162134(void) {

}

void ovl34_8016213c(void) {

}

void ovl34_80162144(void) {

}

void ovl34_8016214c(void) {

}

void ovl34_80162154(void) {

}

void ovl34_8016215c(void) {

}

void ovl34_80162164(void) {

}

void ovl34_8016216c(void) {

}

void ovl34_80162174(void) {

}

void ovl34_8016217c(void) {

}

void ovl34_80162184(void) {

}

void ovl34_8016218c(void) {

}

void ovl34_80162194(void) {

}

void ovl34_8016219c(void) {

}

void ovl34_801621a4(void *arg0, s32 arg1, s32 arg2) {
    extern void (*ovl34_D_80162628[][9])(void *, s32, s32);

    ovl34_D_80162628[(*(u8 *)((u8 *)arg0 + 5)) - 1][*(u8 *)((u8 *)arg0 + 0x26E)](arg0, arg1, arg2);
}

void ovl34_801621ec(void) {

}

void ovl34_801621f4(void) {

}

void ovl34_801621fc(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_a3 = (*(u8 *)((s8 *)(arg0) + (0x26E)));
    ovl34_D_801628b0[(s32)(*(u8 *)((s8 *)(arg0) + (5))) - 1][temp_a3](arg0, arg1, arg2, temp_a3);
}

void ovl34_80162244(void) {

}

void ovl34_8016224c(void *arg0) {
    ((s32 (*)()) (&ovl34_D_80162b14)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl34_80162280(void) {

}

void ovl34_80162288(void) {

}

void ovl34_80162290(void *arg0) {
    ((s32 (*)()) (&ovl34_D_80162b14)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl34_801622c4(Work_u4 *arg0, s32 arg1, s32 arg2) {
    extern GState D_800c76b0;

    extern void func_80032b5c(Work_u4 *, s32);
    extern s32 func_80089d54(Work_u4 *, s32, s32, s32);

    switch (((u8 *)arg0)[6]) {
    case 0:
        ((u8 *)arg0)[6] = 1;
        arg0->f1E8 = (((u8 *)arg0)[5] << 24) + 0x300;
        D_800c76b0.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
        if (((u8 *)arg0)[5] == 0) {
            func_80077adc(0x04000001, &arg0->f28);
        } else {
            func_80077adc(0x04010001, &arg0->f28);
        }
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f04 = 0x01000000;
            arg0->f25C = 0;
            arg0->f26F &= ~0x80;
            D_800c76b0.f19A5C &= ~0x40;
        }
        func_80032b5c(arg0, 0);
        break;
    }
}

void ovl34_801623f0(Work_u6 *arg0, s32 arg1, s32 arg2) {
    extern GState D_800c76b0;

    extern void func_80032b5c(Work_u6 *, s32);
    extern s32 func_80089d54(Work_u6 *, s32, s32, s32);

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x01060300;
        arg0->f04.b.b2 = 1;
        arg0->f1E0 = 0x320;
        arg0->f1E4 = 0;
        D_800c76b0.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
    case 1:
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x400);
        arg0->f1E0 -= 0x96;
        if (arg0->f1E0 < 0x12C) {
            arg0->f1E0 = 0x12C;
        }
        break;
    case 2:
        arg0->f1E8 = 0x02000300;
        arg0->f04.b.b2 = 3;
    case 3:
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x400);
        arg0->f1E0 -= 0x14;
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 4:
        arg0->f04.w = 0x01000000;
        arg0->f25C = 1;
        arg0->f26F &= ~0x80;
        D_800c76b0.f19A5C &= ~0x40;
        break;
    }
    func_80032b5c(arg0, 0x800);
}

void ovl34_80162568(void *arg0) {
    ((s32 (*)()) (&ovl34_D_80162b1c)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}
