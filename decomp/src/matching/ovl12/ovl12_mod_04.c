/* Merged Pure-C TU: ovl12/ovl12_mod_04 (10 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u32 f0;
    u8 pad4[3];
    u8 f7;
    u8 pad8[0x24];
    s32 f2C;
    u8 pad30[0x1B2];
    u16 f1E2;
    u8 pad1E4[5];
    u8 f1E9;
    u8 pad1EA[0x74];
    s16 f25E;
    u8 pad260[0x55];
    s8 f2B5;
} Work;
typedef struct {
    u8 pad00[1];
    s8 f01;
    u8 pad02[3];
    u8 f05;
    s8 f06;
    s8 f07;
} Sub2B4;
typedef struct {
    u32 f00;
    u8 pad04;
    u8 f05;
    union {
        s16 h;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } f06;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x36];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u16 f1E2;
    u8 pad1E4[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x68];
    s16 f25E;
    u8 pad260[0x54];
    Sub2B4 f2B4;
} Work_u1;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x33];
    u8 f2C3;
} Work_u3;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u16 f19A7A;
    u8 pad19A7C[0x2C0];
    Work_u3 *f19D3C;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x19D3C];
    void *f_19D3C;
} GlobalC76B0_u8;

extern u8 ovl12_D_80166c80[];
extern s32 ovl12_D_80166dc8;
extern u8 ovl12_D_80166c90[];
extern u8 ovl12_D_80166c88[];

extern s32 ovl12_80166980();
extern void func_80032dbc();
extern s32 ovl12_801638b4();
extern s32 ovl12_80163c44();

s32 ovl12_8016313c(Work *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern void func_80032bd8(void *, s32, s32);
    extern void func_80077d18(s32, void *);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern void ovl12_8016655c(void *, s32, s32);

    if (arg0->f7 == 0) {
        func_80032bd8(arg0, 0, 0);
        arg0->f1E2 += 0x28;
        if (arg0->f2C >= arg0->f25E) {
            arg0->f7 = 1;
            arg0->f2B5 = 0;
            arg0->f2C = arg0->f25E;
            arg0->f0 = (arg0->f0 & ~0x10000000) | 0x04000000;
            func_80077d18(10, arg0);
        }
        if (arg0->f1E9 != 8) {
            func_80089d54(arg0, arg1, arg2, 0x100);
            return 0;
        }
    } else {
        func_80032b5c(arg0, 0);
        ovl12_8016655c(arg0, 0x40, 0xF0);
        if (func_80089d54(arg0, arg1, arg2, 0x100)) {
            return 1;
        }
    }
    return 0;
}

void ovl12_80163248(Work_u1 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032bd8(Work_u1 *, s32, s32);
    extern u32 func_80033604(void);
    extern void func_80077d18(s32, Work_u1 *);
    extern s32 func_80089d54(Work_u1 *, s32, s32, s32);

    Sub2B4 *sub = &arg0->f2B4;

    switch (arg0->f06.b.f07) {
    case 0:
        arg0->f06.b.f07 = 1;
        arg0->f1E8.w = 0x16000F00;
        arg0->f1F4 = 0;
        arg0->f1E0 >>= 2;
        sub->f06 = 0;
        sub->f07 = 4;
    case 1:
        func_80032bd8(arg0, 0x800, 0);
        arg0->f1E2 += 0x28;
        if (arg0->f2C >= arg0->f25E) {
            arg0->f06.b.f07 = 2;
            arg0->f2B4.f01 = 0;
            arg0->f2C = arg0->f25E;
            arg0->f00 = (arg0->f00 & ~0x10000000) | 0x04000000;
            func_80077d18(0xA, arg0);
        }
        if (arg0->f1E8.b.b1 < 0x11) {
            func_80089d54(arg0, arg1, arg2, 0x100);
        } else {
            arg0->f1E0 = 0;
        }
        break;
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f05 = 2;
            arg0->f06.h = 0;
            sub->f05 = ovl12_D_80166c80[func_80033604() & 7];
        }
        break;
    }
    if (arg0->f1F4 < 0x800) {
        arg0->f66 += 0x80;
        arg0->f1F4 += 0x80;
    }
}

void ovl12_801633f4(void *arg0) {
    ((s32 (*)()) (&ovl12_D_80166dc8)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl12_80163428(Work_u3 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern GlobalC76B0 D_800c76b0;
    extern Work_u3 D_800e1130;

    Work_u3 *p;
    u32 dist;

    if (arg0->f2C3 != 0) {
        p = D_800c76b0.f19D3C;
    } else {
        p = &D_800e1130;
    }
    dist = 3500;
    if ((p->f4 & 0xFFFF0000) == 0x01020000) {
        dist = 5000;
    }
    if (arg0->f28C <= dist) {
        *((s8 *)arg0 + 6) = 2;
        arg0->f1E8 = 0x08000F00;
    } else if ((D_800c76b0.f19A7A & 1) || (D_800c76b0.f19A78 & 0x20)) {
        if (!(D_800c76b0.f19A78 & 0x80)) {
            *((s8 *)arg0 + 6) = 2;
            arg0->f1E8 = 0x08000F00;
            D_800c76b0.f19A78 |= 0x80;
        } else {
            arg0->f1F4 = ovl12_D_80166c90[func_80033604() & 7];
            *((s8 *)arg0 + 6) = 1;
        }
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
}

s32 ovl12_80163570(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    u16 temp_v0;

    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s8 *)((s8 *)(arg0) + (6))) = 2;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08000F00;
    }
    return func_80089d54(arg0, arg1, arg2, 0x100);
}

void ovl12_801635b4(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x08000000);
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xDFFF);
    }
}

void ovl12_80163604(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 func_80089d54();
    extern s32 ovl12_801664d8();

    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        s32 idx;
        s32 r;
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        idx = func_80033604();
        r = ovl12_D_80166c88[idx & 7];
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = r;
    }
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000F00;
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
    func_80089d54(arg0, arg1, arg2, 0x80);
    ovl12_801664d8(arg0);
}

s32 ovl12_801636b8(s32 arg0, s32 arg1, s32 arg2) {
    extern f32 func_80077d18();
    extern s32 func_80089d54();
    extern s32 ovl12_801664d8();

    u8 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000300;
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0x20;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
    }
    if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x1E8)));
        if (temp_v0 != 4) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((temp_v0 + 1) << 0x18) + 0x300);
            if ((*(u8 *)((s8 *)(arg0) + (0x1E8))) == 4) {
                func_80077d18(4, arg0);
            }
        } else {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
        }
    }
    ovl12_801664d8(arg0);
    return ovl12_80166980(arg0, 4, 6);
}

void ovl12_80163770(void *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c();
    extern s32 func_80089d54();
    extern void ovl12_801664d8();
    extern void ovl12_8016655c();
    extern GlobalC76B0_u8 D_800c76b0;
    extern s32 D_800e1130;

    void *target;
    u8 tmp;

    if (*(u8 *)((u8 *)arg0 + 0x2C3) != 0) {
        target = D_800c76b0.f_19D3C;
    } else {
        target = &D_800e1130;
    }
    if (*(u8 *)((u8 *)arg0 + 6) == 0) {
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0x32;
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x09000300;
        *(u8 *)((u8 *)arg0 + 0x25C) &= ~2;
    }
    tmp = *(u8 *)((u8 *)arg0 + 0x1E9);
    if (tmp < 0xF) {
        if (tmp >= 8) {
            ovl12_8016655c(arg0, 0x20, 0x1E);
        }
        func_80032b5c(arg0, 0x800);
        func_80032dbc(arg0, *(s32 *)((u8 *)target + 0x28), *(s32 *)((u8 *)target + 0x30), 0x40);
    }
    if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01020000;
    }
    ovl12_801664d8(arg0);
}

void ovl12_8016387c(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl12_801638b4();
        return;
    }
    ovl12_80163c44();
}
