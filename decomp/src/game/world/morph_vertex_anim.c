/* game/world/morph_vertex_anim.c (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define MORPH_MAX_MODEL_PARTS       10
#define MORPH_PART_WORK_SLOT_OFF    0x120
#define MORPH_PART_WORK_SLOT_STRIDE 0x5E
#define MORPH_BONE_TBL_ALIGN_MASK   0xFFFC

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[10];
} MorphVtx;
typedef struct {
    F5_PTR_CELL(MorphVtx) vtx;
    u8 pad4[12];
} MorphPart;
typedef struct {
    s32 count;
    F5_PTR_CELL(MorphPart) parts;
    s32 pad8;
    F5_PTR_CELL(u32) table;
} MorphModelView;
typedef struct {
    u8 pad0[0xC8];
    F5_PTR_CELL(MorphModelView) model;
} MorphTargetObj;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad[0xA];
} MorphBlendVtx;
typedef struct {
    F5_PTR_CELL(MorphBlendVtx) vtx;
    u8 pad[0xC];
} MorphBlendPart;
typedef struct {
    s32 count;
    F5_PTR_CELL(MorphBlendPart) items;
    s32 reserved08;
    F5_PTR_CELL(u32) vert_table;
} MorphBlendModel;
typedef struct {
    u8 pad[0xC8];
    F5_PTR_CELL(MorphBlendModel) model;
} MorphBlendTarget;
typedef struct {
    u16 cnt;
    u16 flags;
} MorphGroupHdr;
typedef struct { u8 pad0[4]; s32 count; } MorphActorPartHdr;
typedef struct {
    u8 pad0[0xC4]; F5_PTR_CELL(MorphActorPartHdr) part_hdr; u8 padC8[0x16C];
    F5_PTR_CELL(u8) part_work; u8 pad238[0x20]; F5_PTR_CELL(u32) morph_data;
} MorphActorInit;
typedef struct {
    s32 base_offset;
    s32 frame_stride;
    s32 count;
    u16 pairs[2];
} MorphChunkHdr;
typedef struct {
    u8 pad0[2];
    u16 tbl_offset;
    u8 pad4[2];
    u16 bone_count;
} MorphBoneTableHdr;
typedef struct {
    u8 pad0[4];
    s32 frames_offset;
    s32 frame_stride;
} MorphEvalDataHdr;
typedef struct {
    u8 pad0[0x1A4];
    F5_PTR_CELL(MorphBoneTableHdr) bone_table;
    u8 pad1A8[0x8C];
    F5_PTR_CELL(u8) bones;
    u8 pad238[0x20];
    F5_PTR_CELL(MorphEvalDataHdr) morph_data;
} MorphEvalActor;
typedef struct {
    u8 pad0[0xC];
    s32 vert_table;
} MorphEvalModel;
typedef struct {
    s16 w;
    s16 idx;
} BlendEntry;
typedef struct {
    s32 base_offset;
    u32 frame_stride;
    BlendEntry entries[1];
} MorphEvalBlendHdr;
typedef struct {
    u8 pad0[0xC8];
    F5_PTR_CELL(MorphEvalModel) model;
    u8 padCC[0x44];
    u8 part_idx;
    u8 pad111[0xF];
    F5_PTR_CELL(MorphEvalBlendHdr) blend_hdr;
} MorphEvalTarget;
typedef struct {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
    s32 z;
    u8 pad28[0x150];
} Bone178;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct { s16 x, y, z; } SVEC3;
typedef struct { u8 pad0[6]; u16 bone_count; } MorphBoneCountHdr;
typedef struct { u8 pad0[4]; s32 frames_offset; s32 frame_stride; } MorphBoneDataHdr;
typedef struct { u8 pad0[0x1C]; s32 x, y, z; u8 pad28[0x178 - 0x28]; } Part178;
typedef struct { u8 pad0[0x1A4]; F5_PTR_CELL(MorphBoneCountHdr) bone_hdr; u8 pad1A8[0x234 - 0x1A8]; F5_PTR_CELL(Part178) parts; u8 pad238[0x258 - 0x238]; F5_PTR_CELL(MorphBoneDataHdr) morph_data; } MorphBoneActor;
typedef struct { s16 w; s16 frame; } BlendEnt;
typedef struct {
    u8 pad0[8];
    union {
        struct {
            s16 reserved;
            u16 count;
        } hdr;
        BlendEnt ent[1];
    } u;
} BlendHdr;
typedef struct { u8 pad0[0x110]; u8 part_idx; u8 pad111[0xF]; F5_PTR_CELL(BlendHdr) blend_hdr; } MorphBoneTarget;

extern s32 g_morph_anim_init_flag;

void morph_anim_apply_base_verts(MorphTargetObj *target, s16 *src_verts) {
    MorphVtx *buf[MORPH_MAX_MODEL_PARTS];
    MorphModelView *c8 = F5_PTR_GET(target->model, MorphModelView);
    u16 *q;
    u32 *p;
    s32 i;
    MorphVtx **dst;
    MorphPart *parts;

    if (F5_PTR_GET(c8->table, u32) == NULL) {
        return;
    }
    q = (u16 *)F5_PTR_GET(c8->table, u32);
    p = (u32 *)q;
    parts = F5_PTR_GET(c8->parts, MorphPart);
    i = 0;
    if (c8->count > 0) {
        dst = buf;
        do {
            *dst++ = F5_PTR_GET(parts++->vtx, MorphVtx);
            i++;
        } while (i < c8->count);
    }
    for (; i < MORPH_MAX_MODEL_PARTS; i++) {
        buf[i] = NULL;
    }
    i = *p++;
    q += i * 2 + 2;
    do {
        s32 x = *src_verts++;
        s32 y = *src_verts++;
        s32 z = *src_verts++;
        u32 n = *(u16 *)p;
        p++;
        while (1) {
            u32 tmp = n & HALFWORD_MASK;
            n--;
            if (tmp == 0) {
                break;
            }
            {
                u16 i0 = *q++;
                u16 i1 = *q++;
                MorphVtx *v = &buf[i0][i1];
                v->x = x;
                v->y = y;
                v->z = z;
            }
        }
    } while (--i != 0);
}

void morph_anim_blend_target_verts(MorphBlendTarget *target, s16 *src_verts, s32 base_weight, s32 morph_weight) {
    MorphBlendVtx *ptrs[MORPH_MAX_MODEL_PARTS];
    MorphBlendModel *sub;
    u32 *hdr;
    u16 *p;
    MorphGroupHdr *gp;
    MorphBlendPart *it;
    s32 i;
    MorphBlendVtx *dst;

    sub = F5_PTR_GET(target->model, MorphBlendModel);
    hdr = F5_PTR_GET(sub->vert_table, u32);
    if (hdr == 0) {
        return;
    }

    p = (u16 *)hdr;
    gp = (MorphGroupHdr *)hdr;
    it = F5_PTR_GET(sub->items, MorphBlendPart);
    for (i = 0; i < sub->count; i++) {
        ptrs[i] = F5_PTR_GET(it->vtx, MorphBlendVtx);
        it++;
    }
    for (; i < MORPH_MAX_MODEL_PARTS; i++) {
        ptrs[i] = 0;
    }

    i = *(u32 *)gp;
    gp++;
    {
        s32 off = (i * 4) + 4;
        p = (u16 *)((u8 *)p + off);
    }
    do {
        s32 ax = (*src_verts++) * morph_weight;
        s32 ay = (*src_verts++) * morph_weight;
        s32 az = (*src_verts++) * morph_weight;
        u16 n = gp->cnt;
        gp++;

        if (n != 0) {
            u16 a = *p++;
            u16 b = *p++;
            dst = &ptrs[a][b];
            dst->x = (dst->x * base_weight + ax) >> FX_SHIFT;
            dst->y = (dst->y * base_weight + ay) >> FX_SHIFT;
            dst->z = (dst->z * base_weight + az) >> FX_SHIFT;
            n--;
        }
        while (1) {
            u16 a;
            u16 b;
            MorphBlendVtx *d2;
            if (n == 0) {
                break;
            }
            a = *p++;
            b = *p++;
            d2 = &ptrs[a][b];
            d2->x = dst->x;
            d2->y = dst->y;
            d2->z = dst->z;
            n--;
        }
    } while (--i != 0);
}

void morph_anim_init_actor_data(MorphActorInit *actor, u32 *morph_buf) {
    u32 *hdr = morph_buf;
    F5_PTR_SET(actor->morph_data, u32, morph_buf);
    if (morph_buf != NULL && *morph_buf != 0) {
        void **slot;
        s32 n;
        s32 bit = 0;
        morph_buf += 3;
        slot = (void **)(F5_PTR_GET(actor->part_work, u8) + MORPH_PART_WORK_SLOT_OFF);
        n = F5_PTR_GET(actor->part_hdr, MorphActorPartHdr)->count;
        do {
            u32 mask = 1U << bit;
            *slot = NULL;
            if (*hdr & mask) {
                s32 cnt;
                s32 j;
                u16 *p0;
                u16 *p1;
                MorphChunkHdr *chunk = (MorphChunkHdr *)morph_buf;
                *slot = morph_buf;
                cnt = chunk->count;
                p0 = &chunk->pairs[0];
                p1 = &chunk->pairs[1];
                j = cnt;
                while (1) {
                    u16 tmp;
                    j--;
                    if (j == -1) break;
                    tmp = *p0;
                    *p0 = *p1;
                    *p1 = tmp;
                    p1 += 2;
                    p0 += 2;
                }
                morph_buf += cnt + 3;
            }
            slot += MORPH_PART_WORK_SLOT_STRIDE;
            n--;
            bit++;
        } while (n != 0);
    }
}

void morph_anim_eval_part_and_bones(MorphEvalActor *actor, MorphEvalTarget *target) {
    s32 count;
    s32 frame_stride;
    u16 *base;
    u8 *list_ptr;
    MorphEvalBlendHdr *sub120;
    s32 out_of_range;
    MorphEvalDataHdr *p258;
    u32 t;
    MorphBoneTableHdr *p1a4;
    u8 *tbl;
    u8 *lp1;
    u32 entry;
    u32 idx;
    u32 limit;
    s32 rem;
    Bone178 *bones;
    Bone178 *bn;
    u32 b;
    u8 *frames;
    u32 stride;
    s32 i = 1;
    u32 off;
    s32 pad[2];
    (void)&pad;

    if (F5_PTR_GET(target->model, MorphEvalModel)->vert_table == 0) {
        if (g_morph_anim_init_flag == 0) {
            g_morph_anim_init_flag = 1;
        }
        return;
    }
    sub120 = F5_PTR_GET(target->blend_hdr, MorphEvalBlendHdr);
    p258 = F5_PTR_GET(actor->morph_data, MorphEvalDataHdr);
    t = (u32)sub120->base_offset + F5_PTR_ADDR(p258);
    base = F5_PTR(u16, t | ((t << 1) & 1U));
    morph_anim_apply_base_verts((MorphTargetObj *)target, F5_PTR(void, t));

    p1a4 = F5_PTR_GET(actor->bone_table, MorphBoneTableHdr);
    idx = target->part_idx;
    tbl = (u8 *)p1a4 + (p1a4->tbl_offset & MORPH_BONE_TBL_ALIGN_MASK);
    entry = *F5_PTR(u32, F5_PTR_ADDR(tbl) + (idx << 2));
    rem = ((u16 *)sub120)[5];
    stride = sub120->frame_stride >> 1;
    lp1 = tbl + (entry >> 16);
    list_ptr = F5_PTR(u8, F5_PTR_ADDR(lp1) | ((F5_PTR_ADDR(lp1) << 1) & 1U));
    frames = F5_PTR(u8, (u32)p258->frames_offset + F5_PTR_ADDR(p258));
    limit = p1a4->bone_count;
    bones = (Bone178 *)F5_PTR_GET(actor->bones, u8);

    if (((u32)idx << 1) & 1U) { t = F5_PTR(u32, idx)[26]; F5_PTR(u32, idx)[27] = t; F5_PTR(u32, idx)[0] = idx; F5_PTR(u32, idx)[1] = idx; F5_PTR(u32, idx)[2] = idx; F5_PTR(u32, idx)[3] = idx; F5_PTR(u32, idx)[4] = idx; F5_PTR(u32, idx)[5] = idx; F5_PTR(u32, idx)[6] = idx; F5_PTR(u32, idx)[7] = idx; F5_PTR(u32, idx)[8] = limit; F5_PTR(u32, idx)[9] = limit; F5_PTR(u32, idx)[10] = limit; F5_PTR(u32, idx)[11] = limit; F5_PTR(u32, idx)[12] = limit; F5_PTR(u32, idx)[13] = limit; F5_PTR(u32, idx)[14] = limit; F5_PTR(u32, idx)[15] = limit; }
    if (idx < limit) {
        s32 n;
        n = entry & HALFWORD_MASK;
        count = n | ((n << 1) & 1);
        while (--n != -1) {
            Vec3s *v;
            b = *F5_PTR(u8, F5_PTR_ADDR(lp1) ^ 3);
            bn = &bones[b];
            v = F5_PTR(Vec3s, (u32)(b * 6) + F5_PTR_ADDR(frames));
            bn->x = v->x;
            bn->y = v->y;
            bn->z = v->z;
            lp1++;
        }
    }
    frame_stride = p258->frame_stride;
    out_of_range = (limit < idx + 1);
    off = i * stride;
outer_loop:
    {
        MorphEvalBlendHdr *ep = F5_PTR(MorphEvalBlendHdr, (u32)(i * 4) + F5_PTR_ADDR(sub120));
        BlendEntry *be;
        s32 w;
        s32 inv_w;
        s32 m1 = -1;
        do { be = ep->entries; } while (0);
        w = ep->entries[0].w;
        do { do { inv_w = FX_ONE - w; } while (0); } while (0);
        if (w != 0) {
            morph_anim_blend_target_verts((MorphBlendTarget *)target, base + off, inv_w, w);
            if (!out_of_range) {
                u8 *lp = list_ptr;
                u8 *fbase;
                s32 n = count;
                fbase = frames + frame_stride * be->idx;
                loop2:
                do { do { do { n--; } while (0); } while (0); } while (0);
                if (n != m1) {
                    do {
                        s16 *vp;
                        s16 t0, t1, t2;
                        s32 x, y, z;
                        b = *F5_PTR(u8, F5_PTR_ADDR(lp) ^ 3);
                        bn = &bones[b];
                        vp = (s16 *)(fbase + b * 6);
                        t0 = *vp++;
                        x = bn->x * inv_w + t0 * w;
                        t1 = *vp++;
                        y = bn->y * inv_w + t1 * w;
                        t2 = *vp;
                        bn->x = x >> FX_SHIFT;
                        z = bn->z * inv_w + t2 * w;
                        bn->y = y >> FX_SHIFT;
                        bn->z = z >> FX_SHIFT;
                        lp++;
                    } while (0);
                    goto loop2;
                }
                if (((u32)w << 1) & 1U) { F5_PTR(u32, w)[0] = F5_PTR_ADDR(lp); F5_PTR(u32, w)[1] = F5_PTR_ADDR(lp); }
            }
        }
        do { do { do { off += stride; } while (0); } while (0); } while (0);
        do { i++; } while (0);
        do { rem--; } while (0);
        if (rem != 0) {
            goto outer_loop;
        }
    }
    if (((u32)off << 1) & 1U) { *F5_PTR(u32, off) = F5_PTR_ADDR(frames); }
}

void morph_anim_eval_bones_only(MorphBoneActor *actor, MorphBoneTarget *target) {
    MorphBoneDataHdr *s258 = F5_PTR_GET(actor->morph_data, MorphBoneDataHdr);
    Part178 *parts = F5_PTR_GET(actor->parts, Part178);
    u32 num = F5_PTR_GET(actor->bone_hdr, MorphBoneCountHdr)->bone_count;
    u8 *anim = F5_PTR(u8, (u32)s258->frames_offset + F5_PTR_ADDR(s258));
    BlendHdr *hdr = F5_PTR_GET(target->blend_hdr, BlendHdr);
    s32 i;
    s32 cnt;
    s32 bidx = 1;
    s32 stride;
    s32 pad[2];

    if ((u32)(target->part_idx + 1) < num) {
        SVEC3 *src = (SVEC3 *)anim;
        Part178 *dst = &parts[1];
        s32 j = 1;
        i = num - 1;
        while (--i != -1) {
            dst->x = src[j].x;
            dst->y = src[j].y;
            dst->z = src[j].z;
            dst++;
            j++;
        }
    }

    cnt = hdr->u.hdr.count;
    stride = s258->frame_stride;
    do {
        BlendHdr *be_hdr = (BlendHdr *)((u32 *)hdr + bidx);
        s32 w = be_hdr->u.ent[0].w;
        s32 invw = FX_ONE - w;
        s16 *frame_data = (s16 *)(anim + stride * be_hdr->u.ent[0].frame);
        Part178 *dst = &parts[1];
        s32 idx;
        i = num - 1;
        idx = 3;
        while (1) {
                        s16 *fp;
            s32 px, py, pz, bx, by, bz;
            s16 vx, vy, vz;
            if (--i == -1) break;
            fp = &frame_data[idx];
            px = dst->x * invw;
            vx = *fp++;
            bx = vx * w;
            py = dst->y * invw;
            vy = *fp++;
            by = vy * w;
            pz = dst->z * invw;
            vz = *fp;
            idx += 3;
            dst->x = (px + bx) >> FX_SHIFT;
            bz = vz * w;
            dst->y = (py + by) >> FX_SHIFT;
            dst->z = (pz + bz) >> FX_SHIFT;
            dst++;
        }
        bidx++;
    } while (--cnt != 0);
}

typedef struct {
    u8 pad_actor[0x258];
    s32 morph_data_base;
} MorphVertActor;
typedef struct {
    s32 base_offset;
    u32 frame_stride;
    union {
        struct {
            s16 reserved;
            u16 blend_count;
        } hdr;
        BlendEntry entries[1];
    } track;
} MorphBlendTrack;

void morph_anim_eval_verts_only(MorphVertActor *actor, void *target_ptr, void *unused_param, MorphBlendTrack *blend_track) {
    s32 pad[2];
    s32 i = 1;
    s32 base;
    s32 a = blend_track->base_offset;
    s32 b = actor->morph_data_base;
    s32 t = a + b;
    s32 cnt;
    u32 step, off;
    s32 k;
    base = (s32)((u32)t | (((u32)t << 1) & 1U));
    morph_anim_apply_base_verts((MorphTargetObj *)target_ptr, F5_PTR(s16, t));
    k = FX_ONE;
    cnt = blend_track->track.hdr.blend_count;
    step = blend_track->frame_stride >> i;
    off = step;
loop:
    {
        s16 v = i[blend_track->track.entries].w;
        s32 d = k - v;
        if (v != 0) {
            morph_anim_blend_target_verts((MorphBlendTarget *)target_ptr, F5_PTR(s16, base + off * 2), d, v);
        }
    }
    off += step;
    cnt--;
    i++;
    if (cnt != 0) goto loop;
    if ((off << 1) & 1U) { s32 q = F5_PTR(s32, off)[10]; a = F5_PTR(s32, off)[11]; F5_PTR(s32, off)[12] = q; F5_PTR(s32, off)[13] = a; t = F5_PTR(s32, off)[16]; F5_PTR(s32, off)[17] = t; F5_PTR(s32, off)[0] = i; F5_PTR(s32, off)[1] = i; F5_PTR(s32, off)[2] = i; F5_PTR(s32, off)[3] = i; F5_PTR(s32, off)[4] = (s32)F5_PTR_ADDR(target_ptr); F5_PTR(s32, off)[5] = (s32)F5_PTR_ADDR(target_ptr); F5_PTR(s32, off)[6] = (s32)step; }
}
