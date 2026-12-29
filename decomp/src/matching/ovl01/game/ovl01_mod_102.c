/* Merged Pure-C TU: ovl01/game/ovl01_mod_102 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x18];
    s16 f18;
    u8 pad1[0x62];
} S37380;
typedef struct {
    u8 pad0[0x18];
    s16 f18;
    u8 pad1[0x7C - 0x1A];
} S37428Ent;
typedef struct {
    u8 pad0[0x50];
    s32 *f50;
    u8 pad1[4];
    s32 f58;
    s32 f5c;
} S37428Sub;
typedef struct {
    u8 pad0[0x1827C];
    S37428Sub *f1827c;
    u8 pad1[4];
    s32 f18284;
} S37428Glob;

extern s32 D_800c52dc;
extern s32 D_801111d0;
extern S37428Glob D_800c76b0;
extern s32 D_800b8700;
extern u16 D_800ebb30[];

extern void func_8003765c(s32, s32);
extern u32 func_80004cfc(u16, u32, s32, void *);
extern u32 func_800844e4(u32);
u32 func_8003751c(u8 *arg0, u32 arg1, s32 arg2);

s32 func_80037380(void) {
    extern u8 D_800ebb98[16];
    extern s32 D_800ebba8[64];
    extern s32 D_800ebca8[64];
    extern S37380 D_800ebda8[96];

    s32 i;

    for (i = 96; i != 0; ) {
        i--;
        D_800ebda8[i].f18 = 0;
    }
    for (i = 16; i != 0; ) {
        i--;
        D_800ebb98[i] = 0xFF;
    }
    for (i = 64; i != 0; ) {
        i--;
        D_800ebba8[i] = -1;
        D_800ebca8[i] = -1;
    }
    func_8003751c(&D_801111d0, D_800c52dc, 0);
    return 0;
}

s32 func_80037428(void) {
    extern u8 D_800ebb98[16];
    extern s32 D_800ebba8[];
    extern s32 D_800ebca8[];
    extern S37428Ent D_800ebda8[96];

    u32 i = 96;
    S37428Ent *e = D_800ebda8;
    s32 *p;

    e += 96;
    do {
        e--;
        i--;
        e->f18 = 0;
    } while (i != 0);

    i = 8;
    do {
        u8 *q = &D_800ebb98[i];
        u8 v = *q;
        i++;
        if (v == 0xFF) {
            i = 16;
        } else {
            D_800ebba8[v] = -1;
            D_800ebca8[v] = -1;
            *q = 0xFF;
        }
    } while (i < 16);

    p = D_800c76b0.f1827c->f50;
    if (p == NULL) {
        return 0;
    }
    if (*p != -1) {
        D_800c76b0.f18284 = func_8003751c(p, D_800c76b0.f18284, 8);
    }
    func_8003765c(D_800c76b0.f1827c->f5c, D_800c76b0.f1827c->f58);
    return 0;
}

u32 func_8003751c(u8 *arg0, u32 arg1, s32 arg2) {
    extern u8 D_800ebb98[];
    extern u32 D_800ebba8[];
    extern u32 D_800ebca8[];

    u32 i = 0;

    do {
        u8 id;
        u32 ptr;
        u32 sz;
        u32 hdr;
        u32 hi;

        {
            s32 off = i;
            u8 *dst;
            off += arg2;
            dst = D_800ebb98 + off;
            id = *dst = arg0[i];
        }
        if (id == 0xFF) {
            return arg1;
        }
        i++;
        arg1 = (arg1 + 7) & ~7;
        ptr = arg1;
        D_800ebca8[id] = arg1;
        sz = func_80004cfc(D_800ebb30[id], arg1, 1, &D_800b8700);
        arg1 += sz;
        D_800ebba8[id] = ptr;
        hdr = func_800844e4(*(u32 *)ptr);
        hi = hdr >> 16;
        D_800ebca8[id] = ptr + ((((hdr & 0xFFFF) * 2) + hi + 2) * 4);
    } while (i < 8);
    return (arg1 + 7) & ~7;
}
