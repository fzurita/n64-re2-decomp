/* Merged Pure-C TU: ovl01/game/ovl01_mod_141 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u32 f00;
    u8 pad0[0x28 - 4];
    u8 f28;
    u8 pad1[0x234 - 0x29];
    void *f234;
} S4a3e0Arg;
typedef struct {
    u8 pad0[0x24];
    u8 *f24;
} S4a3e0Sub;
typedef struct {
    u8 pad0[0x1827C];
    S4a3e0Sub *f1827c;
    u8 pad1[0x19A41 - 0x18280];
    u8 f19a41;
    u8 pad2[0x215FC - 0x19A42];
    s16 f215fc;
} S4a3e0Glob;
typedef struct {
    u32 f00;
    u8 pad0[0x48];
    s32 f4c;
    u8 pad1[0x178 - 0x50];
} S4a490Item;
typedef struct {
    u8 pad0[0x1A3];
    u8 f1a3;
    u8 pad1[0x234 - 0x1A4];
    S4a490Item *f234;
} S4a490Obj;
typedef struct {
    u8 pad[0x24];
    u8 *f24;
} S4a490Room;
typedef struct {
    u8 pad0[0x1827C];
    S4a490Room *f1827c;
    u8 pad1[0x19A41 - 0x18280];
    u8 f19a41;
    u8 pad2[0x215FC - 0x19A42];
    s16 f215fc;
} S4a490Glob;
typedef struct {
    u8 pad0[0x24];
    s32 unk24;
} S_Sub;
typedef struct {
    u8 pad0[0x1827C];
    S_Sub *unk1827C;
    u8 pad1[0x19A41 - 0x18280];
    u8 unk19A41;
    s16 unk19A42;
    u8 pad2[0x215FC - 0x19A44];
    s16 unk215FC;
} S_800c76b0;
typedef struct {
    s32 unk0;
    s32 unk4[3];
    s32 unk10[4];
} S_Sp50;
typedef struct {
    s16 ob[3];
    s16 flag;
    s16 tc[2];
    s8 n[3];
    u8 padF;
} Vtx4a5bc;
typedef struct {
    Vtx4a5bc *src;
    u8 pad4[8];
    s16 vtx_idx;
    s16 count;
} Entry4a5bc;
typedef struct {
    s32 cnt;
    u32 pad4;
    Entry4a5bc *entries;
} Hdr4a5bc;
typedef struct {
    u8 pad0[0x48];
    Vtx4a5bc *f48;
} ObjA4a5bc;
typedef struct {
    u8 pad0[0xC8];
    Hdr4a5bc *fC8;
    u8 padCC[0x6C];
    u16 f138;
} ObjB4a5bc;

extern u32 D_80124830;
extern s16 D_800f9e40[2][30];

extern void func_80088990(S4a3e0Arg *, void *, u32, void *);
extern void func_8004a23c(s32, S_Sp50 *, u32, s32);
extern void func_80082d4c(s32 *, s32 *);
void func_8004a490(S4a490Obj *arg0);

void func_8004a3e0(S4a3e0Arg *arg0) {
    extern u8 func_8004a328(u8 *, u32, void *);
    extern S4a3e0Glob D_800c76b0;

    s32 pad[24];
    (void)pad;

    if (D_800c76b0.f19a41 == 2 || func_8004a328(D_800c76b0.f1827c->f24 + (D_800c76b0.f215fc << 5), D_800c76b0.f19a41, &arg0->f28)) {
        func_8004a490(arg0);
        D_80124830 |= 1;
        func_80088990(arg0, arg0->f234, arg0->f00, &arg0->f28);
        D_80124830 &= ~1;
    }
}

void func_8004a490(S4a490Obj *arg0) {
    extern u8 func_8004a328(u8 *, u8, s32 *);
    extern S4a490Glob D_800c76b0;

    S4a490Item *p = arg0->f234;
    s32 count = arg0->f1a3;
    u8 f41 = D_800c76b0.f19a41;
    u8 *base = D_800c76b0.f1827c->f24 + (D_800c76b0.f215fc << 5);

    do {
        if (p->f00 & 0x8000) {
            p->f00 &= ~0x4000;
            if (func_8004a328(base, f41, &p->f4c) == 0) {
                p->f00 |= 0x4000;
            }
        }
        count--;
        p++;
    } while (count != 0);
}

void func_8004a554(void) {
    extern S_800c76b0 D_800c76b0;

    u8 pad[64];
    S_Sp50 sp50;

    func_8004a23c(D_800c76b0.unk1827C->unk24 + (D_800c76b0.unk215FC << 5), &sp50, D_800c76b0.unk19A41, D_800c76b0.unk19A42);
    func_80082d4c(sp50.unk4, sp50.unk10);
}

void func_8004a5b4(void) {

}

void func_8004a5bc(ObjA4a5bc *arg0, ObjB4a5bc *arg1) {
    Hdr4a5bc *hdr = arg1->fC8;
    Vtx4a5bc *dst_base = arg0->f48;
    Entry4a5bc *entry = hdr->entries;
    s32 scale;
    s32 cnt;
    s32 delta[3];

    if (dst_base == NULL || entry == NULL) {
        if (entry != NULL) {
            hdr->entries = NULL;
        }
        return;
    }
    {
        u16 idx = arg1->f138;
        s32 col = idx & 0x7FFF;
        s32 row = idx >> 15;
        scale = D_800f9e40[row][col];
    }
    cnt = hdr->cnt;
    for (;;) {
        Vtx4a5bc *src;
        Vtx4a5bc *dst;
        s32 n;
        if (--cnt == -1) {
            break;
        }
        src = entry->src;
        n = entry->count;
        dst = &dst_base[entry->vtx_idx];
        for (;;) {
            if (n == 0) {
                goto inner_done;
            }
            n -= 3;
            delta[0] = (src->n[0] * scale) >> 6;
            delta[1] = (src->n[1] * scale) >> 6;
            delta[2] = (src->n[2] * scale) >> 6;

            *(u32 *)&dst->ob[2] = *(u32 *)&src->ob[2];
            dst->ob[0] = src->ob[0] + delta[0];
            dst->ob[1] = src->ob[1] + delta[1];
            dst->ob[2] = src->ob[2] + delta[2];
            dst->flag = src->flag;
            dst++;
            src++;

            *(u32 *)&dst->ob[2] = *(u32 *)&src->ob[2];
            dst->ob[0] = src->ob[0] + delta[0];
            dst->ob[1] = src->ob[1] + delta[1];
            dst->ob[2] = src->ob[2] + delta[2];
            dst->flag = src->flag;
            dst++;
            src++;

            *(u32 *)&dst->ob[2] = *(u32 *)&src->ob[2];
            dst->ob[0] = src->ob[0] + delta[0];
            dst->ob[1] = src->ob[1] + delta[1];
            dst->ob[2] = src->ob[2] + delta[2];
            dst->flag = src->flag;
            dst++;
            src++;
        }
        inner_done:
        entry++;
    }
}
