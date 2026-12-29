/* Merged Pure-C TU: ovl01/game/ovl01_mod_095 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad1[4];
    s32 **f1828c;
    u8 pad2[0x19A76 - 0x18290];
    u8 f19a76;
    u8 pad3[0x19D38 - 0x19A77];
    s32 *f19d38[32];
} S31ae0G;
typedef struct { s32 count; u8 pad4[4]; u8 *items; u8 padC[4]; } Group;
typedef struct { u8 pad0[4]; s32 count; Group *groups; } Header;
typedef struct { u8 pad0[0x48]; s32 f48; Header *f4C; } Arg31b80;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad19A60[0x28];
    u8 f19A88;
} Sys31C14;
typedef struct {
    u8 pad0[0x8];
    u8 f08;
    u8 pad09[0x6F];
    u8 f78[0x40];
    s32 fB8;
    s32 fBC;
    u8 padC0[0x4];
    s32 fC4;
    u8 padC8[0xC];
    s16 fD4;
    s16 fD6;
    u8 padD8[0x4];
    s32 fDC;
    u8 padE0[0xC4];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    s32 f21C;
    s32 f220;
    s32 f224;
    s32 f228;
    u8 pad22C[0x2C];
    s32 f258;
} Obj31C14;
typedef struct {
    s32 w[8];
} Blk32;
typedef struct {
    u8 b[8];
} Blk8U;
typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    u8 f_0x8;
    u8 f_0x9;
    u8 pad_0[2];
    s8 f_0xC;
    u8 pad_0D[7];
    u16 mat[3][3];
    u8 pad_26[2];
    s32 f_0x28;
    s32 f_0x2C;
    s32 f_0x30;
    u16 f_0x34;
    u16 f_0x36;
    u16 f_0x38;
    u8 pad_2[0x2A];
    s16 f_0x64;
    s16 f_0x66;
    s16 f_0x68;
    u8 pad_3[2];
    s32 f_0x6C;
    s32 f_0x70;
    u8 pad_4[0x50];
    s32 f_0xC4;
    u8 pad_5[4];
    s32 f_0xCC;
    u8 pad_6[0x50];
    Blk32 blk120;
    Blk32 blk140;
    Blk32 blk160;
    u8 pad_7[0x20];
    u8 f_0x1A0;
    u8 f_0x1A1;
    u8 f_0x1A2;
    u8 pad_8;
    s32 f_0x1A4;
    u8 pad_9[2];
    u16 f_0x1AA;
    u8 pad_A[0xC];
    Blk32 blk1B8;
    Blk8U blk1D8;
    u8 pad_B[6];
    s8 f_0x1E6;
    u8 pad_C[5];
    s8 f_0x1EC;
    u8 pad_D[3];
    s16 f_0x1F0;
    u8 pad_E[2];
    s16 f_0x1F4;
    s16 f_0x1F6;
    u8 pad_F[0x1A];
    u16 f_0x212;
    u8 pad_10[4];
    s32 f_0x218;
    s32 f_0x21C;
    s32 f_0x220;
    s32 f_0x224;
    s32 f_0x228;
    s32 f_0x22C;
    s32 f_0x230;
    u8 pad_11[0x24];
    s32 f_0x258;
    u8 pad_12[2];
    u16 f_0x25E;
    u8 pad_13[8];
    s16 f_0x268;
    u8 f_0x26A;
    u8 f_0x26B;
    s16 f_0x26C;
    u8 pad_14;
    s8 f_0x26F;
    s16 f_0x270;
    s16 f_0x272;
    s16 f_0x274;
    s16 f_0x276;
    s16 f_0x278;
    s16 f_0x27A;
    u8 pad_15[4];
    s32 f_0x280;
    s32 f_0x284;
    u8 pad_16[0x18];
    s32 f_0x2A0;
    s32 f_0x2A4;
} Obj31;
typedef struct {
    u8 pad0[0x18284];
    Obj31 *f_18284;
    u8 pad1[4];
    Obj31 **f_1828C;
    u8 pad2[0x19A76 - 0x18290];
    u8 f_19A76;
    u8 pad3[0x19D38 - 0x19A77];
    Obj31 *tbl[34];
} S_800c76b0;
typedef struct {
    u8 pad[0x19A76];
    u8 unk19A76;
} S_800c76b0_u5;
typedef struct {
    u8 pad_0[0x19F40];
    void *tbl1[0x60];
    void *tbl2[0x60];
    s16 f_1A240;
    s16 pad_1A242;
    s16 f_1A244;
} SysC76B0;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Arg327ecA;
typedef struct {
    u8 pad0[8];
    s32 f8;
} Arg327ecB;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 pad[16];
} Buf327ec;
typedef struct {
    u16 f0;
    u16 f2;
} S_slot;
typedef struct {
    u8 pad0[0x19DC0];
    s32 f19DC0[0x60];
    s32 f19F40[2][0x60];
    S_slot f1A240[2];
} S_800c76b0_u8;
typedef struct {
    s32 f0;
    u32 f4;
    u8 *f8;
    u8 *fC;
} S_res;
typedef struct {
    u16 off;
    u8 val;
    u8 pad;
} S_patch;

extern s32 D_800b867c;
extern s32 D_800b8680;
extern s32 D_800e8eb8;
extern u8 D_800eb1d8[];
extern u16 D_800eb1e8[];
extern s32 D_800eb290;
extern u16 D_80126c80[];
extern u16 D_801287b0[];
extern u16 D_80128a10[];
extern u16 D_80128c70[];
extern u16 D_80128ed0[];
extern u16 D_800e9048[3][3];
extern s32 D_80161cf0;
extern s32 D_80161cf0_16;
extern s32 D_80161cf0_17;
extern s32 D_80164694;
extern s32 D_80161cf0_19;
extern s32 D_80164608;
extern s32 D_80161cf0_21;
extern s32 D_80161cf0_22;
extern s32 D_80161cf0_23;
extern s32 D_80161cf0_24;
extern s32 D_80161cf0_25;
extern s32 D_80162c1c;
extern s32 D_80163264;
extern s32 D_80161cf0_28;
extern s32 D_80161cf0_29;
extern s32 D_80161cf0_30;
extern s32 D_80161cf0_31;
extern s32 D_80161cf0_32;
extern s32 D_80161cf0_33;
extern s32 D_80161cf0_35;
extern s32 D_80161cf0_36;
extern s32 D_80161cf0_38;
extern s32 D_80161cf0_39;
extern s32 D_80161cf0_40;
extern s32 D_80161cf0_42;
extern s32 D_80161cf0_43;
extern s32 D_80161cf0_46;
extern s32 D_80161cf0_47;
extern s32 D_8016e880;
extern s32 D_8016e880_16;
extern s32 D_8016e880_17;
extern s32 D_80171224;
extern s32 D_8016e880_19;
extern s32 D_80171198;
extern s32 D_8016e880_21;
extern s32 D_8016e880_22;
extern s32 D_8016e880_23;
extern s32 D_8016e880_24;
extern s32 D_8016e880_25;
extern s32 D_8016f7ac;
extern s32 D_8016fdf4;
extern s32 D_8016e880_28;
extern s32 D_8016e880_29;
extern s32 D_8016e880_30;
extern s32 D_8016e880_31;
extern s32 D_8016e880_32;
extern s32 D_8016e880_33;
extern s32 D_8016e880_35;
extern s32 D_8016e880_36;
extern s32 D_8016e880_38;
extern s32 D_8016e880_39;
extern s32 D_8016e880_40;
extern s32 D_8016e880_42;
extern s32 D_8016e880_43;
extern s32 D_8016e880_46;
extern s32 D_8016e880_47;
extern u8 *D_800eb264[2];

extern s32 rom_archive_load_entry(u16, s32, s32, void *);
extern s32 rom_archive_load_entry_sync(u16, s32, s32, void *);
extern s32 rom_load_delta_stream(u16, s32);
extern s32 rom_load_chunk_table(u16, s32);
extern void mdlutil_fixup_model_ptrs(s32);
extern s32 bitflag_test(void *, s32);
extern s32 t64rq_load_texture_set(s32, s32 *, s32 *, s32, void *);
extern s32 t64rq_load_dual_texture_set(s32, s32 *, s32 *, s32, void *);
extern void t64rq_validate_mesh_tex_ids(void *, s32);
extern void morph_anim_init_actor_data(Obj31 *, s32);
extern Obj31 *mdlutil_clone_model_instance(Obj31 *, Obj31 *, void *);
extern s32 skelanim_assign_part_buffer(Obj31 *, Obj31 *);
extern Obj31 *skelanim_init_skeleton_full(Obj31 *, s32, s32, s32);
extern void skelanim_reset_bone_poses(Obj31 *, Obj31 **);
extern void z104_stream_open_at(Buf327ec *, s32, s32);
extern void z104_stream_close(Buf327ec *, s32);
extern void z104_inflate_buffer(Buf327ec *, s32, s32, s32);
extern S_res *rom_get_segment_entry(s32);

void em_mgr_alloc_work_pool(void) {
    extern S31ae0G D_800c76b0;

    S31ae0G *g = &D_800c76b0;
    s32 cnt = g->f19a76;
    s32 cur = g->f18284;
    s32 idx = -1;
    s32 stride = 0x300;

    g->f18284 = cur + cnt * stride;
    do {
        cur = (cur + 8) & ~7;
        g->f19d38[idx + 2] = (s32 *)cur;
        *(s32 *)cur = 0;
        cur += stride;
        idx++;
    } while (--cnt != 0);
    g->f1828c = &g->f19d38[idx + 2];
}

void em_mgr_post_init_noop(void) {

}

s32 em_mgr_alloc_mesh_vtx_buf(Arg31b80 *arg0, s32 arg1) {
    s32 total = 0;
    s16 off = 0;
    Header *hdr = arg0->f4C;
    s32 n = hdr->count;
    Group *g = hdr->groups;
    for (;;) {
        u8 *it;
        if (--n == -1) break;
        it = g->items;
        if (it != 0) {
            s32 m = g->count;
            m--;
            while (m != -1) {
                s32 v;
                *(s16 *)(it + 0xC) = off;
                v = *(s16 *)(it + 0xE);
                do { it += 0x10; } while (0);
                m--;
                total += v;
                off += v;
            }
        }
        g++;
    }
    if (total > 0) {
        arg1 = (arg1 + 7) & ~7;
        arg0->f48 = arg1;
        arg1 += total * 0x10;
    } else {
        arg0->f48 = 0;
    }
    return arg1;
}

s32 em_mgr_load_enemy_assets(s32 arg0, Obj31C14 *arg1, s32 arg2) {
    extern Sys31C14 D_800c76b0;

    u8 id;
    u16 *tbl;
    s32 idx;
    u16 *entry;
    s32 s1, s4;
    s32 ptr;
    u16 i;

    id = arg1->f08;
    if ((u32)(id - 0x50) < 0xBU) {
        if (id & 1) {
            if (bitflag_test(&D_800e8eb8, 6) != 0) {
                id = 0x59;
            }
        } else {
            if (bitflag_test(&D_800e8eb8, 5) != 0) {
                id = 0x58;
            }
            if (bitflag_test(&D_800e8eb8, 0xF) != 0) {
                id = 0x5A;
            }
        }
    }
    idx = ((id - 0x10) * 4) + 2;
    if (D_800c76b0.f19A5C >= 0) {
        if (D_800c76b0.f19A88 == 0xE) {
            tbl = D_80128c70;
        } else {
            tbl = D_801287b0;
        }
    } else if ((u32)(D_800c76b0.f19A88 - 0xC) < 2U) {
        tbl = D_80128ed0;
    } else {
        tbl = D_80128a10;
    }
    ptr = (arg2 + 7) & ~7;
    entry = (u16 *)((u32)(idx * 2) + (u32)tbl);
    s1 = entry[0];
    s4 = entry[1];
    arg1->fC4 = ptr;
    ptr += rom_archive_load_entry(D_80126c80[s4 + 7], ptr, 0, &D_800b867c);
    mdlutil_fixup_model_ptrs(arg1->fC4);
    ptr = em_mgr_alloc_mesh_vtx_buf(arg1->f78, ptr);
    t64rq_validate_mesh_tex_ids(arg1->f78, s1);
    if ((arg0 == 0x1C) || (arg0 == 0x1F) || (arg0 == 0x1E) || (arg0 == 0x21) || (arg0 == 0x22) || (arg0 == 0x24)) {
        D_800eb290 = -2;
    }
    if (s1 >= 0) {
        if (arg0 == 0x4A) {
            ptr = t64rq_load_dual_texture_set(ptr, &arg1->fB8, &arg1->fBC, s1, arg1->f78);
        } else {
            ptr = t64rq_load_texture_set(ptr, &arg1->fB8, &arg1->fBC, s1, arg1->f78);
        }
    } else {
        arg1->fB8 = 0;
        arg1->fBC = 0;
        arg1->fD4 = 0;
        arg1->fD6 = 0;
    }
    ptr = (ptr + 7) & ~7;
    arg1->fDC = -1;
    arg1->f218 = ptr;
    ptr = (rom_load_delta_stream(D_80126c80[s4 + 1], ptr) + 7) & ~7;
    arg1->f1A4 = ptr;
    ptr = (rom_load_chunk_table(D_80126c80[s4 + 2], ptr) + 7) & ~7;
    arg1->f220 = ptr;
    ptr = (rom_load_delta_stream(D_80126c80[s4 + 3], ptr) + 7) & ~7;
    arg1->f21C = ptr;
    ptr = (rom_load_chunk_table(D_80126c80[s4 + 4], ptr) + 7) & ~7;
    arg1->f228 = ptr;
    ptr = (rom_load_delta_stream(D_80126c80[s4 + 5], ptr) + 7) & ~7;
    arg1->f224 = ptr;
    ptr = (rom_load_chunk_table(D_80126c80[s4 + 6], ptr) + 7) & ~7;

    for (i = 0; D_800eb1d8[i] != 0xFF; i++) {
        if (arg1->f08 == D_800eb1d8[i]) {
            break;
        }
    }
    if (D_800eb1d8[i] != 0xFF) {
        arg1->f258 = ptr;
        ptr += rom_archive_load_entry_sync(D_800eb1e8[i], ptr, 0, &D_800b8680);
        ptr = (ptr + 7) & ~7;
    } else {
        arg1->f258 = 0;
    }
    return ptr;
}

Obj31 *em_mgr_spawn_enemy(u8 arg0) {
    extern S_800c76b0 D_800c76b0;

    S_800c76b0 *g = &D_800c76b0;
    Obj31 *found = NULL;
    Obj31 **p = g->tbl;
    Obj31 *obj;
    Obj31 *cand;
    Obj31 *tmp;
    s32 flags;
    s32 cnt;
    s32 i, j;
    u16 (*drow)[3];
    u16 (*srow)[3];

    do {
        obj = *p;
        if (obj->f_0x8 == arg0) {
            found = obj;
            if (!(obj->f_0x0 & 1)) {
                goto reuse;
            }
        }
        p++;
    } while (p != g->f_1828C);

    if (found == NULL) {
        return NULL;
    }

    p = &g->tbl[2];
    cand = *p;
    cnt = 0x20;
    flags = cand->f_0x0 & 1;
    obj = NULL;
    goto chk_slot;
next_slot:
    cnt--;
    p++;
    if (cnt == 0) {
        goto done_slot;
    }
    cand = *p;
    flags = cand->f_0x0 & 1;
chk_slot:
    if (flags != 0) {
        goto next_slot;
    }
    obj = cand;
done_slot:
    if (obj != NULL) {
        goto alloc_new;
    }
    return NULL;

reuse:
    obj->f_0x4 = 0;
    skelanim_reset_bone_poses(obj, p);
    obj->f_0x0 |= 1;
    g->f_19A76++;
    return obj;

alloc_new:
    if (p >= g->f_1828C) {
        g->f_1828C = p + 1;
    }
    tmp = g->f_18284;
    *p = tmp;
    g->f_19A76++;
    obj = tmp;
    obj->f_0x258 = found->f_0x258;
    obj->f_0x218 = found->f_0x218;
    obj->f_0x1A4 = found->f_0x1A4;
    obj->f_0x220 = found->f_0x220;
    obj->f_0x21C = found->f_0x21C;
    obj->f_0x228 = found->f_0x228;
    obj->f_0x224 = found->f_0x224;
    obj->f_0x230 = found->f_0x230;
    obj->f_0x22C = found->f_0x22C;
    obj->f_0xC4 = found->f_0xC4;
    obj->f_0x6C = 0x808080;
    obj->f_0x26B = found->f_0x26B;
    obj->f_0x1A1 = found->f_0x1A1;
    obj->f_0x1A0 = found->f_0x1A0;
    obj->f_0xCC = obj->f_0xC4 + 0x1C;
    obj->f_0x8 = found->f_0x8;
    obj->f_0x1AA = found->f_0x1AA;
    obj->f_0x1A2 = found->f_0x1A2;
    obj->f_0x25E = found->f_0x25E;
    obj->f_0x2A0 = found->f_0x2A0;
    obj->f_0x2A4 = found->f_0x2A4;
    obj->f_0x9 = found->f_0x9;
    obj->blk120 = found->blk120;
    obj->blk140 = found->blk140;
    obj->blk160 = found->blk160;
    obj->blk1B8 = found->blk1B8;
    obj->blk1D8 = found->blk1D8;
    obj->f_0x70 = found->f_0x70;
    obj->f_0x34 = found->f_0x34;
    obj->f_0x36 = found->f_0x36;
    obj->f_0x38 = found->f_0x38;
    obj->f_0x212 = found->f_0x212;
    obj->f_0x26A = found->f_0x26A;
    obj->f_0x284 = found->f_0x284;
    tmp = mdlutil_clone_model_instance(found, obj, (u8 *)obj + 0x300);
    obj->f_0x28 = found->f_0x28;
    obj->f_0x2C = found->f_0x2C;
    obj->f_0x30 = found->f_0x30;
    obj->f_0x64 = 0;
    obj->f_0x66 = 0;
    obj->f_0x68 = 0;
    drow = obj->mat;
    for (i = 2, srow = D_800e9048; i != -1; i--) {
        u16 *dp = *drow;
        u16 *sp;
        for (j = 2, sp = *srow; j != -1; j--) {
            *dp++ = *sp++;
        }
        drow++;
        srow++;
    }
    obj->f_0x0 = 1;
    obj->f_0xC = cnt;
    obj->f_0x4 = 0;
    obj->f_0x26C = 0;
    obj->f_0x26F = 0;
    obj->f_0x1F0 = 0;
    obj->f_0x1E6 = 0;
    obj->f_0x268 = 0;
    obj->f_0x278 = 0;
    obj->f_0x27A = 0x1000;
    obj->f_0x270 = 0;
    obj->f_0x272 = 0;
    obj->f_0x274 = 0;
    obj->f_0x276 = 0;
    obj->f_0x1F4 = 0;
    obj->f_0x1F6 = 0;
    obj->f_0x1EC = g->f_19A76 & 7;
    obj->f_0x2A0 = 0;
    obj->f_0x2A4 = 0;
    obj->f_0x280 = 0;
    tmp = skelanim_init_skeleton_full(obj, skelanim_assign_part_buffer(obj, tmp), obj->f_0x1A4, 0);
    morph_anim_init_actor_data(obj, obj->f_0x258);
    g->f_18284 = tmp;
    return obj;
}

void em_mgr_free_enemy(s32 *arg0) {
    extern S_800c76b0_u5 D_800c76b0;

    arg0[0] = 0;
    arg0[1] = 0;
    D_800c76b0.unk19A76 -= 1;
}

void em_mgr_init_overlay_tables(void) {
    extern SysC76B0 D_800c76b0;

    D_800c76b0.f_1A240 = 0xFF;
    D_800c76b0.f_1A244 = 0xFF;

    D_800c76b0.tbl1[0] = &D_80161cf0;
    D_800c76b0.tbl1[1] = &D_80161cf0;
    D_800c76b0.tbl1[2] = &D_80161cf0;
    D_800c76b0.tbl1[3] = &D_80161cf0;
    D_800c76b0.tbl1[4] = &D_80161cf0;
    D_800c76b0.tbl1[5] = &D_80161cf0;
    D_800c76b0.tbl1[6] = &D_80161cf0;
    D_800c76b0.tbl1[7] = &D_80161cf0;
    D_800c76b0.tbl1[8] = &D_80161cf0;
    D_800c76b0.tbl1[9] = &D_80161cf0;
    D_800c76b0.tbl1[10] = &D_80161cf0;
    D_800c76b0.tbl1[11] = &D_80161cf0;
    D_800c76b0.tbl1[12] = &D_80161cf0;
    D_800c76b0.tbl1[13] = &D_80161cf0;
    D_800c76b0.tbl1[14] = &D_80161cf0;
    D_800c76b0.tbl1[15] = &D_80161cf0;

    D_800c76b0.tbl1[16] = &D_80161cf0_16;
    D_800c76b0.tbl1[17] = &D_80161cf0_17;
    D_800c76b0.tbl1[18] = &D_80164694;
    D_800c76b0.tbl1[19] = &D_80161cf0_19;
    D_800c76b0.tbl1[20] = &D_80164608;
    D_800c76b0.tbl1[21] = &D_80161cf0_21;
    D_800c76b0.tbl1[22] = &D_80161cf0_22;
    D_800c76b0.tbl1[23] = &D_80161cf0_23;
    D_800c76b0.tbl1[24] = &D_80161cf0_24;
    D_800c76b0.tbl1[25] = &D_80161cf0_25;
    D_800c76b0.tbl1[26] = &D_80162c1c;
    D_800c76b0.tbl1[27] = &D_80163264;
    D_800c76b0.tbl1[28] = &D_80161cf0_28;
    D_800c76b0.tbl1[29] = &D_80161cf0_29;
    D_800c76b0.tbl1[30] = &D_80161cf0_30;
    D_800c76b0.tbl1[31] = &D_80161cf0_31;
    D_800c76b0.tbl1[32] = &D_80161cf0_32;
    D_800c76b0.tbl1[33] = &D_80161cf0_33;
    D_800c76b0.tbl1[35] = &D_80161cf0_35;
    D_800c76b0.tbl1[36] = &D_80161cf0_36;
    D_800c76b0.tbl1[38] = &D_80161cf0_38;
    D_800c76b0.tbl1[39] = &D_80161cf0_39;
    D_800c76b0.tbl1[40] = &D_80161cf0_40;
    D_800c76b0.tbl1[42] = &D_80161cf0_42;
    D_800c76b0.tbl1[43] = &D_80161cf0_43;
    D_800c76b0.tbl1[46] = &D_80161cf0_46;
    D_800c76b0.tbl1[47] = &D_80161cf0_47;

    D_800c76b0.tbl2[0] = &D_8016e880;
    D_800c76b0.tbl2[1] = &D_8016e880;
    D_800c76b0.tbl2[2] = &D_8016e880;
    D_800c76b0.tbl2[3] = &D_8016e880;
    D_800c76b0.tbl2[4] = &D_8016e880;
    D_800c76b0.tbl2[5] = &D_8016e880;
    D_800c76b0.tbl2[6] = &D_8016e880;
    D_800c76b0.tbl2[7] = &D_8016e880;
    D_800c76b0.tbl2[8] = &D_8016e880;
    D_800c76b0.tbl2[9] = &D_8016e880;
    D_800c76b0.tbl2[10] = &D_8016e880;
    D_800c76b0.tbl2[11] = &D_8016e880;
    D_800c76b0.tbl2[12] = &D_8016e880;
    D_800c76b0.tbl2[13] = &D_8016e880;
    D_800c76b0.tbl2[14] = &D_8016e880;
    D_800c76b0.tbl2[15] = &D_8016e880;

    D_800c76b0.tbl2[16] = &D_8016e880_16;
    D_800c76b0.tbl2[17] = &D_8016e880_17;
    D_800c76b0.tbl2[18] = &D_80171224;
    D_800c76b0.tbl2[19] = &D_8016e880_19;
    D_800c76b0.tbl2[20] = &D_80171198;
    D_800c76b0.tbl1[41] = &D_80161cf0_30;
    D_800c76b0.tbl2[21] = &D_8016e880_21;
    D_800c76b0.tbl2[22] = &D_8016e880_22;
    D_800c76b0.tbl2[23] = &D_8016e880_23;
    D_800c76b0.tbl2[24] = &D_8016e880_24;
    D_800c76b0.tbl2[25] = &D_8016e880_25;
    D_800c76b0.tbl2[26] = &D_8016f7ac;
    D_800c76b0.tbl2[27] = &D_8016fdf4;
    D_800c76b0.tbl2[28] = &D_8016e880_28;
    D_800c76b0.tbl2[29] = &D_8016e880_29;
    D_800c76b0.tbl2[30] = &D_8016e880_30;
    D_800c76b0.tbl2[31] = &D_8016e880_31;
    D_800c76b0.tbl2[32] = &D_8016e880_32;
    D_800c76b0.tbl2[33] = &D_8016e880_33;
    D_800c76b0.tbl2[35] = &D_8016e880_35;
    D_800c76b0.tbl2[36] = &D_8016e880_36;
    D_800c76b0.tbl2[38] = &D_8016e880_38;
    D_800c76b0.tbl2[39] = &D_8016e880_39;
    D_800c76b0.tbl2[40] = &D_8016e880_40;
    D_800c76b0.tbl2[42] = &D_8016e880_42;
    D_800c76b0.tbl2[43] = &D_8016e880_43;
    D_800c76b0.tbl2[46] = &D_8016e880_46;
    D_800c76b0.tbl2[41] = &D_8016e880_30;
    D_800c76b0.tbl2[47] = &D_8016e880_47;
}

s32 em_mgr_load_overlay_bin(Arg327ecA *arg0, Arg327ecB *arg1) {
    extern void romdma_read_sync_swapped_args(s32, s32, s32);
    extern s32 D_8010b6f8;

    Buf327ec buf;
    s32 f4 = arg0->f4;

    if (f4 != 0) {
        if (f4 != arg0->fC - arg0->f8) {
            s32 ret;
            z104_stream_open_at(&buf, D_8010b6f8, f4);
            z104_inflate_buffer(&buf, arg0->f0, arg1->f8, arg0->f4);
            ret = buf.f14;
            z104_stream_close(&buf, 2);
            return ret;
        }
        romdma_read_sync_swapped_args(arg0->f0, arg0->f8, f4);
    }
    return 0;
}

void em_mgr_load_enemy_overlay(s32 arg0) {
    extern void romdma_read_sync_swapped_args(s32, S_patch *, u32);
    extern S_800c76b0_u8 D_800c76b0;
    extern S_patch *D_8010b6f8;

    S_800c76b0_u8 *g = &D_800c76b0;
    s32 slot;
    s32 id;
    S_res *r0;
    S_res *r1;

    if (g->f19F40[0][arg0 - 0x10] == 0) {
        return;
    }
    id = arg0;
    if ((u32)(arg0 - 0x10) < 0x10U) {
        id = 0x10;
    }
    if (id == 0x10) {
        for (slot = 1; slot >= 0; slot--) {
            if (g->f1A240[slot].f0 == id) {
                g->f1A240[slot].f2 = 1;
                g->f19DC0[arg0 - 0x10] = g->f19F40[slot][arg0 - 0x10];
                return;
            }
        }
        if (g->f1A240[1].f2 == 0) {
            slot = 1;
        } else if (g->f1A240[0].f2 == 0) {
            slot = 0;
        }
    } else {
        for (slot = 0; slot < 2; slot++) {
            if (g->f1A240[slot].f0 == id) {
                g->f1A240[slot].f2 = 1;
                return;
            }
        }
        if (g->f1A240[0].f2 == 0) {
            slot = 0;
        } else if (g->f1A240[1].f2 == 0) {
            slot = 1;
        }
    }
    g->f1A240[slot].f2 = 1;
    g->f1A240[slot].f0 = id;
    g->f19DC0[arg0 - 0x10] = g->f19F40[slot][arg0 - 0x10];
    if (id == 0x39) {
        id = 0x2E;
    }
    r0 = rom_get_segment_entry(D_800eb264[0][id - 0x10]);
    if (slot == 0) {
        em_mgr_load_overlay_bin(r0, r0);
        return;
    }
    r1 = rom_get_segment_entry(D_800eb264[slot][id - 0x10]);
    if (r1->fC != r1->f8) {
        s32 i, cnt, pos;
        S_patch *pp;
        em_mgr_load_overlay_bin(r0, r1);
        romdma_read_sync_swapped_args(r1->f0, D_8010b6f8, r1->f4);
        pos = 0;
        cnt = r1->f4 >> 2;
        pp = D_8010b6f8;
        for (i = 0; i < cnt; i++) {
            pos += pp[i].off;
            r1->f8[pos] = pp[i].val;
        }
    }
}
