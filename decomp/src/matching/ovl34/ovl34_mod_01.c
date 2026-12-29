/* Merged Pure-C TU: ovl34/ovl34_mod_01 (26 TUs, profile=gcc281_o2_asn64) */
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

extern s32 D_800e1158;
extern void (*ovl34_D_801625f0[])(void *, s32, s32);
extern s32 ovl34_D_80162610;
extern s32 ovl34_D_80162618;
extern s32 ovl34_D_80162620;
extern s32 ovl34_D_80162628;
extern s32 ovl34_D_80162628_b;

extern void func_8004db5c();
extern void func_8004dcb8();
extern void func_800653d0();
extern void func_800339dc();
extern s32 ovl34_80162290();
extern s32 ovl34_80162568();
extern s32 func_80032e74();
extern s32 func_80089d54();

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
