/* Merged Pure-C TU: ovl12/ovl12_mod_01 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x19A60];
    s32 f19A60;
} GState;
typedef struct {
    u8 pad0[0x4];
    u8 f04;
    u8 pad5[0x8];
    u8 f0D;
    u8 padE[0x1A];
    s32 f28;
    s32 f2C;
    s32 f30;
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0x16A];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x5C];
    u8 f2CC;
    u8 f2CD;
    u8 f2CE;
} Work;
typedef struct {
    u8 pad00[0x130];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
} Part;
typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } st;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x100];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    u8 pad136[0x2];
    s16 f138;
    s16 f13A;
    u8 pad13C[0x1A];
    s16 f156;
    u8 pad158[0x52];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[0x2];
    u32 f1E8;
    u8 pad1EC;
    u8 f1ED;
    u8 f1EE;
    u8 f1EF;
    u8 pad1F0[0x2];
    u16 f1F2;
    u8 pad1F4[0x12];
    u8 f206;
    u8 pad207;
    u8 f208[0x2C];
    Part *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x8];
    u8 f25C;
    u8 f25D;
    u8 pad25E[0x6];
    s16 f264;
    u8 pad266[0x2];
    s16 f268;
    u8 pad26A[0x2];
    s16 f26C;
    u8 pad26E[0x16];
    u32 f284;
    u8 pad288[0x2];
    s16 f28A;
    u8 pad28C[0x28];
    u32 f2B4[12];
} Work_u1;
typedef struct {
    u8 pad0[0x183D8];
    void *f183D8;
    u8 pad1[0x19A3C - 0x183DC];
    u32 f19A3C;
} S_c76b0;

extern void (*ovl12_D_80166d08[])(Work *, s32, s32);
extern s32 D_800e1130;
extern u16 ovl12_D_80166c98[];
extern u16 ovl12_D_80166cb8[];
extern u8 ovl12_D_80166d28[];
extern s32 ovl12_D_80166d34;
extern u8 ovl12_D_80166c80[];

extern void func_8004db5c(Work *);
extern void func_8004dcb8(Work *, s32);
extern void func_800339dc(void *, s32, s32, s32, void *);
extern void ovl12_80166414(void);
extern s32 func_80077d18();
extern s32 func_80032b5c();
extern s32 func_80032dbc();
extern s32 func_800653d0();
extern s32 func_80065628();
extern s32 ovl12_801664d8();
extern s32 ovl12_80166980();

void ovl12_80161cf0(Work *arg0) {
    extern GState D_800c76b0;

    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }
    if (arg0->f2CE != 0) {
        arg0->f2CE--;
    }
    ovl12_D_80166d08[arg0->f04](arg0, arg0->f1A4, arg0->f218);
    func_8004db5c(arg0);
    func_8004dcb8(arg0, 0x400);
    if ((arg0->f28 == arg0->f34 && arg0->f30 == arg0->f38) || arg0->f0D != 0xFF) {
        arg0->f2CC++;
    } else {
        arg0->f2CC = 0;
    }
}

void ovl12_80161dd0(Work_u1 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80089d54(Work_u1 *, s32, s32, s32);
    extern S_c76b0 D_800c76b0;

    u8 *s2 = (u8 *)arg0->f2B4;
    u32 i;
    u32 r;

    arg0->st.w = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    for (i = 0; i < 12; i++) {
        arg0->f2B4[i] = 0;
    }

    r = func_80033604() & 3;
    arg0->f1F2 = ((D_800c76b0.f19A3C & 0x20) ? ovl12_D_80166cb8[func_80033604() & 0xF] : ovl12_D_80166c98[func_80033604() & 0xF]) + r;

    arg0->f1EF = 0xD;
    arg0->f1EE = 0xD;
    arg0->f1ED = 0xD;
    func_800339dc(arg0->f208, 0, 0x025804B0, 0, &arg0->f28);

    arg0->f284 = 1;
    arg0->f130 = 0x1F4;
    arg0->f132 = 0;
    arg0->f134 = -0x3E8;
    arg0->f156 = 0x258;
    arg0->f13A = 0x3E8;
    arg0->f138 = 0x258;
    arg0->f12C = 0x258;
    arg0->f12E = 0x258;
    arg0->f28A = 0x258;
    arg0->f250 = &D_800e1130;
    arg0->f25C = 0;
    arg0->f25D = 2;

    for (i = 2; i < 4; i++) {
        Part *p = &arg0->f234[i];
        p->f130 = 0;
        p->f132 = 0;
        p->f134 = 0x20;
        p->f136 = 0;
        p->f138 = 0x180;
        p->f13A = 0x80;
    }

    arg0->f1E0 = 0;
    arg0->f1E2 = 0;
    arg0->f1E4 = 0;
    arg0->st.b.f05 = ovl12_D_80166d28[arg0->f1AA & 0x7F];

    switch (arg0->f1AA) {
    case 0:
    case 1:
    case 4:
        arg0->f1E8 = ((func_80033604() & 0x3F) << 16) + 0x01000F00;
        arg0->f00 |= 0x0C000000;
        break;
    case 2:
    case 6:
        arg0->f1E8 = ((func_80033604() & 0xF) << 16) + 0x02000F00;
        arg0->f00 |= 0x0C000000;
        break;
    case 0x2003:
        arg0->f1E8 = 0x06000F00;
        arg0->f00 |= 0x04000000;
        break;
    case 7:
        arg0->f1E8 = ((func_80033604() & 0x1F) << 16) + 0x0B000F00;
        arg0->f206 = (func_80033604() & 3) + 1;
        arg0->f25C &= ~2;
        s2[0x15] = 1;
        arg0->st.b.f07 = 1;
    case 8:
        arg0->f1E8 = 0xF00;
        s2[0x15] = 1;
        arg0->f00 |= 0x08000000;
        break;
    case 9:
        arg0->f1E8 = ((func_80033604() & 0x3F) << 16) + 0x01000F00;
        s2[0x16] = 1;
        arg0->f00 |= 0x0C000000;
        break;
    default:
        arg0->f00 |= 0x0C000000;
        break;
    }

    func_80089d54(arg0, arg1, arg2, 0x100);
    D_800c76b0.f183D8 = (void *)ovl12_80166414;
}

void ovl12_80162140(void *arg0) {
    ((s32 (*)()) (&ovl12_D_80166d34)[(*(u8 *)((s8 *)(arg0) + (5)))])();
    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x40000) {
        func_80077d18(8, arg0);
    }
}

s32 ovl12_801621a0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 func_80089d54();

    s32 var_s3;
    u16 temp_v0;
    u8 temp_v1;
    void *temp_s2;

    var_s3 = 0;
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    switch (temp_v1) {
    case 0:
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x1E;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x04000000);
        (*(s8 *)((s8 *)(temp_s2) + (1))) = 0;
        (*(s8 *)((s8 *)(temp_s2) + (0x15))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        break;
    case 1:
        func_80032b5c(arg0, 0);
        if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
            { s32 r = func_80033604(); u8 v = 3; if (!(r & 0x1F)) v = 2; (*(u8 *)((s8 *)(arg0) + (6))) = v; }
            (*(u8 *)((s8 *)(arg0) + (0x2B4))) = func_80065628();
            if ((*(u8 *)((s8 *)(arg0) + (6))) == 2) {
                (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0x5AU;
                (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
            }
        }
        break;
    case 2:
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F6))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000F00;
        }
        break;
    case 3:
        var_s3 = func_800653d0(arg0, 0, (*(u8 *)((s8 *)(arg0) + (0x2B4))), 1) & 0xFF;
        func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x10);
        func_80032b5c(arg0, 0);
        if (!((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1)) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    ovl12_801664d8(arg0);
    if (((*(u8 *)((s8 *)(temp_s2) + (7))) == 0) && !(func_80033604() & 0x3F)) {
        (*(u8 *)((s8 *)(temp_s2) + (7))) = ovl12_D_80166c80[func_80033604() & 7];
    }
    ovl12_80166980(arg0, 4, 6);
    return var_s3;
}
