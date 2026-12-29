/* Merged Pure-C TU: ovl01/game/ovl01_mod_122 (13 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 x, y, z, pad;
} SVec4;
typedef struct {
    u8 pad0[0x16];
    s16 tx;
    u8 pad18[2];
    s16 ty;
    u8 pad1C[2];
    s16 tz;
} Mat42;
typedef struct {
    u8 pad[0x80];
    s32 x, y, z;
} S_131550;
typedef struct {
    s16 x, y, z;
} S_139a70;
typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 pad8[0xC];
    s32 f14;
} S_tex;
typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 pad4[4];
    u8 f8;
    u8 f9;
    u8 padA[0x18];
    u16 f22;
    S_tex *f24;
} S_item;

extern Mat42 D_80139a50;
extern u16 D_800efc50;
extern u16 D_800efc52;
extern S_131550 D_80131550;
extern s16 D_80139a78;
extern s32 D_800efd94;
extern s32 D_800efd9c;
extern s32 D_800efda0;
extern s32 D_800efda4;

extern s32 func_8004276c(void *, void *, void *);
extern s32 func_80040bb4(s32);
extern s32 func_80042de0();
extern s32 func_80044548(s32, S_item *);
extern s32 func_80043988();
extern s32 func_80043930(s32, s32);

void func_80042f9c(SVec4 *arg0, SVec4 *arg1, SVec4 *arg2) {
    extern SVec4 D_80139a70;
    extern SVec4 D_80139a80;
    extern SVec4 D_80139a88;
    extern SVec4 D_80139a90;

    SVec4 sp10;

    {
        s32 qx, qy;
        D_80139a70 = *arg2;
        func_8004276c(&D_80139a50, &D_80139a70, &sp10);
        sp10.x += D_80139a50.tx;
        sp10.y += D_80139a50.ty;
        sp10.z += D_80139a50.tz;
        if (sp10.z == 0) {
            sp10.z += 1;
        }
        qx = (s32)(sp10.x * D_800efc50) / sp10.z;
        qy = (s32)(sp10.y * D_800efc52) / sp10.z;
        D_80139a90.z = sp10.z;
        qx += 0xA0;
        D_80139a90.x = qx;
        qy += 0x78;
        D_80139a90.y = qy;
    }

    {
        s32 qx, qy;
        D_80139a70 = *arg1;
        func_8004276c(&D_80139a50, &D_80139a70, &sp10);
        sp10.x += D_80139a50.tx;
        sp10.y += D_80139a50.ty;
        sp10.z += D_80139a50.tz;
        if (sp10.z == 0) {
            sp10.z += 1;
        }
        qx = (s32)(sp10.x * D_800efc50) / sp10.z;
        qy = (s32)(sp10.y * D_800efc52) / sp10.z;
        D_80139a88.z = sp10.z;
        qx += 0xA0;
        D_80139a88.x = qx;
        qy += 0x78;
        D_80139a88.y = qy;
    }

    {
        s32 qx, qy;
        D_80139a70 = *arg0;
        func_8004276c(&D_80139a50, &D_80139a70, &sp10);
        sp10.x += D_80139a50.tx;
        sp10.y += D_80139a50.ty;
        sp10.z += D_80139a50.tz;
        if (sp10.z == 0) {
            sp10.z += 1;
        }
        qx = (s32)(sp10.x * D_800efc50) / sp10.z;
        qy = (s32)(sp10.y * D_800efc52) / sp10.z;
        D_80139a80.z = sp10.z;
        qx += 0xA0;
        D_80139a80.x = qx;
        qy += 0x78;
        D_80139a80.y = qy;
    }
}

void func_80043374(void *arg0) {
    extern s16 D_80139a80;

    (*(u16 *)(arg0)) = (u16) (*(s16 *)(&D_80139a80));
    (*(u16 *)((s8 *)(arg0) + (2))) = (u16) (*(u16 *)((s8 *)(&D_80139a80) + (2)));
    (*(u16 *)((s8 *)(arg0) + (4))) = (u16) (*(u16 *)((s8 *)(&D_80139a80) + (4)));
}

s32 func_80043398(s32 *arg0) {
    extern S_139a70 D_80139a70;

    s32 dx = D_80139a70.x - D_80131550.x;
    s32 dy = D_80139a70.y - D_80131550.y;
    s32 dz = D_80139a70.z - D_80131550.z;
    s32 r = func_80040bb4(dx * dx + dy * dy + dz * dz);
    *arg0 = r;
    return r;
}

void func_8004341c(s32 *arg0) {
    extern s16 D_80139a80;

    *arg0 = ((*(s16 *)(&D_80139a80)) << 0x10) | (*(u16 *)((s8 *)(&D_80139a80) + (2)));
}

void func_8004343c(void *arg0) {
    extern s16 D_80139a80;

    (*(s32 *)(arg0)) = (s32) (*(s16 *)(&D_80139a80));
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s16 *)((s8 *)(&D_80139a80) + (2)));
    (*(s32 *)((s8 *)(arg0) + (8))) = (s32) (*(s16 *)((s8 *)(&D_80139a80) + (4)));
}

void func_80043460(s32 *arg0, s32 *arg1, s32 *arg2) {
    extern s16 D_80139a80;
    extern s16 D_80139a88;
    extern s16 D_80139a90;

    *arg0 = ((*(s16 *)(&D_80139a80)) << 0x10) | (*(u16 *)((s8 *)(&D_80139a80) + (2)));
    *arg1 = ((*(s16 *)(&D_80139a88)) << 0x10) | (*(u16 *)((s8 *)(&D_80139a88) + (2)));
    *arg2 = ((*(s16 *)(&D_80139a90)) << 0x10) | (*(u16 *)((s8 *)(&D_80139a90) + (2)));
}

s16 func_800434b8(void) {
    return D_80139a78;
}

s16 func_800434c8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 *arg6) {
    func_80042de0();
    func_8004341c(arg3);
    func_80042de0(arg1);
    func_8004341c(arg4);
    func_80042de0(arg2);
    func_8004341c(arg5);
    *arg6 = (s32) D_80139a78;
    return D_80139a78;
}

s16 func_80043560(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 *arg8) {
    func_80042de0();
    func_8004341c(arg4);
    func_80042de0(arg1);
    func_8004341c(arg5);
    func_80042de0(arg2);
    func_8004341c(arg6);
    func_80042de0(arg3);
    func_8004341c(arg7);
    *arg8 = (s32) D_80139a78;
    return D_80139a78;
}

void func_80043620(void) {
    D_800efd94 = -1;
    D_800efda0 = 0;
    D_800efd9c = 0;
    D_800efda4 = -1;
}

s32 func_80043648(s32 arg0, S_item *arg1, S_item *arg2) {
    S_item *q;
    S_item *saved;
    S_tex *tex;
    s32 key;

    D_800efd94 = -1;
    D_800efda0 = 0;
    D_800efd9c = 0;
    saved = arg1;
    for (q = arg1; arg1 != arg2; arg1++, q = arg1) {
        tex = arg1->f24;
        if (tex != NULL && arg1->f22 != 0 && arg1->f3 != 2) {
            key = tex->f14 + (arg1->f8 >> 1) + (tex->f4 >> 1) * arg1->f9;
            for (; q != arg2; q++) {
                tex = q->f24;
                if (tex != NULL && (tex->f14 + (q->f8 >> 1) + (tex->f4 >> 1) * q->f9) == key) {
                    arg0 = func_80044548(arg0, q);
                }
            }
        }
    }
    D_800efd94 = -1;
    D_800efda0 = 0;
    D_800efd9c = 0;
    arg1 = saved;
    for (q = arg1; arg1 != arg2; arg1++, q = arg1) {
        tex = arg1->f24;
        if (tex != NULL && arg1->f22 != 0) {
            key = tex->f14 + (arg1->f8 >> 1) + (tex->f4 >> 1) * arg1->f9;
            for (; q != arg2; q++) {
                tex = q->f24;
                if (tex != NULL && (tex->f14 + (q->f8 >> 1) + (tex->f4 >> 1) * q->f9) == key) {
                    arg0 = func_80044548(arg0, q);
                }
            }
        }
    }
    return arg0;
}

s32 func_80043868(s32 arg0, s32 arg1, s32 arg2) {
    D_800efd94 = -1;
    D_800efda0 = 0;
    D_800efd9c = 0;
    while (arg1 != arg2) {
        arg0 = func_80043988(arg0, arg1, 0, 0);
        arg1 += 0x14;
    }
    return arg0;
}

s32 func_800438d4(s32 arg0, s32 arg1, s32 arg2) {
    D_800efd94 = -1;
    D_800efd9c = 0;
    while (arg1 != arg2) {
        arg0 = func_80043930(arg0, arg1);
        arg1 += 0x10;
    }
    return arg0;
}
