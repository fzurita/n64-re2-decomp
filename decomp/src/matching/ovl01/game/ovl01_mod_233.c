/* Merged Pure-C TU: ovl01/game/ovl01_mod_233 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x1E8];
    u8 unk1E8;
    u8 unk1E9;
    u8 unk1EA;
    u8 pad1EB[0x49];
    void *unk234;
    u8 pad238[0x42];
    s16 unk27A;
} Actor89;
typedef struct {
    u8 pad0[0x18288];
    Actor89 *unk18288;
} S_800c76b0;
typedef struct {
    u16 unk0;
    u16 unk2;
    u32 unk4;
} AnimHdr;
typedef struct {
    s32 m[5];
} Mat5;
typedef struct {
    u32 unk0;
    s32 unk4;
    Mat5 unk8;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0xE6];
    union {
        u32 w;
        struct { s16 x; s16 y; } s;
    } unk114;
    s16 unk118;
    u8 pad11A[0x5E];
} Part8A;
typedef struct {
    u8 pad0[0x1E8];
    u8 f1e8;
    u8 f1e9;
    u8 pad1[0x214 - 0x1EA];
    void *f214;
} S8aeec;

extern S_800c76b0 D_800c76b0;
extern s32 D_8012bd70[3];

extern void func_80040e58(void *, void *);
extern void func_80041d6c(void *, void *);
extern void func_80089c3c(void *, void *, void *, s32);

s32 func_8008aa08(AnimHdr *arg0, u8 *arg1, u32 *arg2, u16 arg3) {
    s32 mat1[8];
    s32 mat2[8];
    u8 pad_hi[0x80];
    Actor89 *actor;
    Part8A *part;
    Part8A *part0;
    u32 *p;
    u32 count;
    u32 count2;
    u32 lerp_cnt;
    s32 weight;
    s32 inv_w;
    u32 max_frame;
    u32 cur_frame;
    u32 b;

    actor = D_800c76b0.unk18288;
    {
        u32 off = (arg0->unk4 >> 18) * (*arg2 & 0xFFF);
        p = (u32 *)((u8 *)arg0 + arg0->unk0);
        part0 = (Part8A *)actor->unk234;
        p += off;
    }
    weight = ((s16 *)p)[0];
    max_frame = *(u16 *)(arg1 + actor->unk1E8 * 4 + 2);
    weight *= actor->unk27A;
    part0->unk1C = ((s16 *)p)[1];
    part0->unk20 = weight >> 12;
    part0->unk24 = ((s16 *)p)[3];
    lerp_cnt = actor->unk1EA;
    count2 = *(u16 *)((u8 *)arg0 + 6);
    if (lerp_cnt != 0) {
        s32 x0;
        weight = arg3 * lerp_cnt;
        x0 = part0->unk28;
        D_8012bd70[0] = x0;
        D_8012bd70[1] = part0->unk2A;
        D_8012bd70[2] = part0->unk2C;
        inv_w = 0x1000 - weight;
        part0->unk1C = (part0->unk1C * inv_w + x0 * weight) >> 12;
        part0->unk20 = (part0->unk20 * inv_w + D_8012bd70[1] * weight) >> 12;
        part0->unk24 = (part0->unk24 * inv_w + D_8012bd70[2] * weight) >> 12;
    }
    p += 3;
    part0->unk28 = (s16)part0->unk1C;
    part0->unk2A = (s16)part0->unk20;
    part0->unk2C = (s16)part0->unk24;

    part = part0;
    count = count2;
    while (
        part->unk114.w = ((*p & 0xFFF) << 16) | ((*p & 0x00FFF000) >> 12),
        b = *p >> 24,
        p++,
        part->unk118 = (s16)(b | ((*p & 0xF) << 8)),
        part++,
        --count != 0
    ) {
        part->unk114.w = ((*p & 0xFFF0) << 12) | ((*p & 0x0FFF0000) >> 16);
        {
            u32 b = *p >> 28;
            p++;
            part->unk118 = (s16)(b | ((*p & 0xFF) << 4));
        }
        part++;
        if (--count == 0) break;

        part->unk114.w = ((*p & 0x000FFF00) << 8) | (*p >> 20);
        p++;
        part->unk118 = (s16)(*p & 0xFFF);
        part++;
        if (--count == 0) break;

        {
            u32 v = *p++;
            part->unk114.w = ((v & 0x00FFF000) << 4) | ((v >> 24) | ((*p & 0xF) << 8));
            part->unk118 = (s16)((*p & 0xFFF0) >> 4);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->unk114.w = (v & 0x0FFF0000) | ((v >> 28) | ((*p & 0xFF) << 4));
            part->unk118 = (s16)((*p & 0x000FFF00) >> 8);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->unk114.w = ((v >> 4) & 0x0FFF0000) | (*p & 0xFFF);
            part->unk118 = (s16)((*p & 0x00FFF000) >> 12);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->unk114.w = ((v >> 8) & 0x0FFF0000) | ((*p & 0xF) << 24) | ((*p & 0xFFF0) >> 4);
            part->unk118 = (s16)((*p & 0x0FFF0000) >> 16);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->unk114.w = ((v >> 12) & 0x0FFF0000) | ((*p & 0xFF) << 20) | ((*p & 0x000FFF00) >> 8);
            part->unk118 = (s16)(*p++ >> 20);
            part++;
            if (--count == 0) break;
        }
    }

    if (lerp_cnt == 0) {
        do {
            func_80040e58(&part0->unk114, &part0->unk8);
            func_80041d6c(&part0->unk8, &part0->unk8);
            part0++;
        } while (--count2 != 0);
    } else {
        actor->unk1EA--;
        do {
            mat1[0] = part0->unk8.m[0];
            mat1[1] = part0->unk8.m[1];
            mat1[2] = part0->unk8.m[2];
            mat1[3] = part0->unk8.m[3];
            mat1[4] = part0->unk8.m[4];
            func_80040e58(&part0->unk114, mat2);
            func_80089c3c(mat1, mat2, &part0->unk8, 0xFFF - weight);
            part0++;
        } while (--count2 != 0);
    }

    cur_frame = ++actor->unk1E9;
    if (cur_frame >= max_frame) {
        actor->unk1E9 = 0;
        return 1;
    }
    return 0;
}

s32 func_8008aeec(S8aeec *arg0, u8 *arg1) {
    u8 *ent = arg1;
    u32 v;
    u32 cnt;
    u8 *base;
    u8 old;

    ent += arg0->f1e8 * 4;
    v = *(u32 *)ent;
    cnt = v & 0xFFFF;
    base = arg1 + (v >> 16);
    old = arg0->f1e9;
    ent = base + old * 4;
    arg0->f214 = ent;
    if (++arg0->f1e9 >= cnt) {
        arg0->f1e9 = 0;
        return 1;
    }
    return 0;
}
