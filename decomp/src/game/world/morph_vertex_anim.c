/* game/world/morph_vertex_anim.c (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"

#define MORPH_MAX_MODEL_PARTS       10
#define MORPH_PART_WORK_SLOT_OFF    0x120
#define MORPH_PART_WORK_SLOT_STRIDE 0x5E
#define MORPH_BONE_TBL_ALIGN_MASK   0xFFFC

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
    s16 s;
    s16 t;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} MorphVtx;
typedef struct {
    RE2_PTR_CELL(MorphVtx) vtx;
    RE2_PTR_CELL(void) nrm_ptr;
    RE2_PTR_CELL(void) prim_ptr;
    RE2_PTR_CELL(void) extra_ptr;
} MorphPart;
typedef struct {
    s32 count;
    RE2_PTR_CELL(MorphPart) parts;
    RE2_PTR_CELL(MorphPart) alt_parts;
    Re2Word32 vert_table;
} MorphModelView;
typedef struct {
    u16 cnt;
    u16 flags;
} MorphGroupHdr;
typedef struct {
    s16 ver;
    s16 flag;
    s32 count;
} MorphActorPartHdr;
typedef struct {
    s32 base_offset;
    s32 frame_stride;
    s32 count;
    u16 pairs[2];
} MorphChunkHdr;
typedef struct {
    RE2_BE_PAIR(u16 be_flg, u16 tbl_offset);
    RE2_BE_PAIR(u16 hdr_flags, u16 bone_count);
} MorphBoneTableHdr;
typedef struct {
    s16 w;
    s16 idx;
} BlendEntry;
typedef struct {
    s32 base_offset;
    u32 frame_stride;
    union {
        struct {
            RE2_BE_PAIR(s16 reserved, u16 blend_count);
        } hdr;
        BlendEntry entries[1];
    } track;
} MorphBlendTrack;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern s32 g_morph_anim_init_flag;

void morph_anim_apply_base_verts(Re2Actor *target, s16 *src_verts) {
    MorphVtx *buf[MORPH_MAX_MODEL_PARTS];
    MorphModelView *c8 = RE2_PTR_GET(target->model, MorphModelView);
    u16 *q;
    u32 *p;
    s32 i;
    MorphVtx **dst;
    MorphPart *parts;

    if (RE2_PTR_GET(c8->vert_table.p, u32) == NULL) {
        return;
    }
    q = (u16 *)RE2_PTR_GET(c8->vert_table.p, u32);
    p = (u32 *)q;
    parts = RE2_PTR_GET(c8->parts, MorphPart);
    i = 0;
    if (c8->count > 0) {
        dst = buf;
        do {
            *dst++ = RE2_PTR_GET(parts++->vtx, MorphVtx);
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

void morph_anim_blend_target_verts(Re2Actor *target, s16 *src_verts, s32 base_weight, s32 morph_weight) {
    MorphVtx *ptrs[MORPH_MAX_MODEL_PARTS];
    MorphModelView *sub;
    u32 *hdr;
    u16 *p;
    MorphGroupHdr *gp;
    MorphPart *it;
    s32 i;
    MorphVtx *dst;

    sub = RE2_PTR_GET(target->model, MorphModelView);
    hdr = RE2_PTR_GET(sub->vert_table.p, u32);
    if (hdr == 0) {
        return;
    }

    p = (u16 *)hdr;
    gp = (MorphGroupHdr *)hdr;
    it = RE2_PTR_GET(sub->parts, MorphPart);
    for (i = 0; i < sub->count; i++) {
        ptrs[i] = RE2_PTR_GET(it->vtx, MorphVtx);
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
            MorphVtx *d2;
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

void morph_anim_init_actor_data(Re2Actor *actor, u32 *morph_buf) {
    u32 *hdr = morph_buf;
    RE2_PTR_SET(actor->morph_data, u32, morph_buf);
    if (morph_buf != NULL && *morph_buf != 0) {
        RE2_PTR_CELL(void) *slot;
        s32 n;
        s32 bit = 0;
        morph_buf += 3;
        slot = (RE2_PTR_CELL(void) *)(RE2_PTR_GET(actor->parts, u8) + MORPH_PART_WORK_SLOT_OFF);
        n = RE2_PTR_GET(actor->part_hdr, MorphActorPartHdr)->count;
        do {
            u32 mask = 1U << bit;
            RE2_PTR_SET(*slot, void, NULL);
            if (*hdr & mask) {
                s32 cnt;
                s32 j;
                u16 *p0;
                u16 *p1;
                MorphChunkHdr *chunk = (MorphChunkHdr *)morph_buf;
                RE2_PTR_SET(*slot, void, morph_buf);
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

void morph_anim_eval_part_and_bones(Re2Actor *actor, Re2Actor *target) {
    s32 count;
    s32 frame_stride;
    u16 *base;
    u8 *list_ptr;
    MorphBlendTrack *sub120;
    s32 out_of_range;
    Re2MorphWork *p258;
    u32 t;
    MorphBoneTableHdr *p1a4;
    u8 *tbl;
    u8 *lp1;
    u32 entry;
    u32 idx;
    u32 limit;
    s32 rem;
    Re2PartsWork *bones;
    Re2PartsWork *bn;
    u32 b;
    u8 *frames;
    u32 stride;
    s32 i = 1;
    u32 off;
    s32 pad[2];
    (void)&pad;

    if (RE2_PTR_GET(target->model, MorphModelView)->vert_table.s == 0) {
        if (g_morph_anim_init_flag == 0) {
            g_morph_anim_init_flag = 1;
        }
        return;
    }
    sub120 = RE2_PTR(MorphBlendTrack, target->col_x);
    p258 = RE2_PTR_GET(actor->morph_data, Re2MorphWork);
    t = (u32)sub120->base_offset + RE2_PTR_ADDR(p258);
    base = RE2_PTR(u16, t | ((t << 1) & 1U));
    morph_anim_apply_base_verts(target, RE2_PTR(void, t));

    p1a4 = RE2_PTR(MorphBoneTableHdr, actor->anim_chunk_ptr);
    idx = target->part_idx;
    tbl = (u8 *)p1a4 + (p1a4->tbl_offset & MORPH_BONE_TBL_ALIGN_MASK);
    entry = *RE2_PTR(u32, RE2_PTR_ADDR(tbl) + (idx << 2));
    rem = RE2_U32_LO16((u32 *)sub120 + 2);
    stride = sub120->frame_stride >> 1;
    lp1 = tbl + (entry >> 16);
    list_ptr = RE2_PTR(u8, RE2_PTR_ADDR(lp1) | ((RE2_PTR_ADDR(lp1) << 1) & 1U));
    frames = RE2_PTR(u8, (u32)p258->frames_offset + RE2_PTR_ADDR(p258));
    limit = p1a4->bone_count;
    bones = RE2_PTR_GET(actor->parts, Re2PartsWork);

    if (((u32)idx << 1) & 1U) { t = RE2_PTR(u32, idx)[26]; RE2_PTR(u32, idx)[27] = t; RE2_PTR(u32, idx)[0] = idx; RE2_PTR(u32, idx)[1] = idx; RE2_PTR(u32, idx)[2] = idx; RE2_PTR(u32, idx)[3] = idx; RE2_PTR(u32, idx)[4] = idx; RE2_PTR(u32, idx)[5] = idx; RE2_PTR(u32, idx)[6] = idx; RE2_PTR(u32, idx)[7] = idx; RE2_PTR(u32, idx)[8] = limit; RE2_PTR(u32, idx)[9] = limit; RE2_PTR(u32, idx)[10] = limit; RE2_PTR(u32, idx)[11] = limit; RE2_PTR(u32, idx)[12] = limit; RE2_PTR(u32, idx)[13] = limit; RE2_PTR(u32, idx)[14] = limit; RE2_PTR(u32, idx)[15] = limit; }
    if (idx < limit) {
        s32 n;
        n = entry & HALFWORD_MASK;
        count = n | ((n << 1) & 1);
        while (--n != -1) {
            Vec3s *v;
            b = *RE2_BE_PTR_XOR3(lp1);
            bn = &bones[b];
            v = RE2_PTR(Vec3s, (u32)(b * 6) + RE2_PTR_ADDR(frames));
            bn->local_tx = v->x;
            bn->local_ty = v->y;
            bn->local_tz = v->z;
            lp1++;
        }
    }
    frame_stride = p258->frame_stride;
    out_of_range = (limit < idx + 1);
    off = i * stride;
outer_loop:
    {
        MorphBlendTrack *ep = RE2_PTR(MorphBlendTrack, (u32)(i * 4) + RE2_PTR_ADDR(sub120));
        BlendEntry *be;
        s32 w;
        s32 inv_w;
        s32 m1 = -1;
        do { be = ep->track.entries; } while (0);
        w = ep->track.entries[0].w;
        do { do { inv_w = FX_ONE - w; } while (0); } while (0);
        if (w != 0) {
            morph_anim_blend_target_verts(target, base + off, inv_w, w);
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
                        b = *RE2_BE_PTR_XOR3(lp);
                        bn = &bones[b];
                        vp = (s16 *)(fbase + b * 6);
                        t0 = *vp++;
                        x = bn->local_tx * inv_w + t0 * w;
                        t1 = *vp++;
                        y = bn->local_ty * inv_w + t1 * w;
                        t2 = *vp;
                        bn->local_tx = x >> FX_SHIFT;
                        z = bn->local_tz * inv_w + t2 * w;
                        bn->local_ty = y >> FX_SHIFT;
                        bn->local_tz = z >> FX_SHIFT;
                        lp++;
                    } while (0);
                    goto loop2;
                }
                if (((u32)w << 1) & 1U) { RE2_PTR(u32, w)[0] = RE2_PTR_ADDR(lp); RE2_PTR(u32, w)[1] = RE2_PTR_ADDR(lp); }
            }
        }
        do { do { do { off += stride; } while (0); } while (0); } while (0);
        do { i++; } while (0);
        do { rem--; } while (0);
        if (rem != 0) {
            goto outer_loop;
        }
    }
    if (((u32)off << 1) & 1U) { *RE2_PTR(u32, off) = RE2_PTR_ADDR(frames); }
}

void morph_anim_eval_bones_only(Re2Actor *actor, Re2Actor *target) {
    Re2MorphWork *s258 = RE2_PTR_GET(actor->morph_data, Re2MorphWork);
    Re2PartsWork *parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
    u32 num = RE2_PTR(MorphBoneTableHdr, actor->anim_chunk_ptr)->bone_count;
    u8 *anim = RE2_PTR(u8, (u32)s258->frames_offset + RE2_PTR_ADDR(s258));
    MorphBlendTrack *hdr = RE2_PTR(MorphBlendTrack, target->col_x);
    s32 i;
    s32 cnt;
    s32 bidx = 1;
    s32 stride;
    s32 pad[2];

    if ((u32)(target->part_idx + 1) < num) {
        Vec3s *src = (Vec3s *)anim;
        Re2PartsWork *dst = &parts[1];
        s32 j = 1;
        i = num - 1;
        while (--i != -1) {
            dst->local_tx = src[j].x;
            dst->local_ty = src[j].y;
            dst->local_tz = src[j].z;
            dst++;
            j++;
        }
    }

    cnt = hdr->track.hdr.blend_count;
    stride = s258->frame_stride;
    do {
        MorphBlendTrack *be_hdr = (MorphBlendTrack *)((u32 *)hdr + bidx);
        s32 w = be_hdr->track.entries[0].w;
        s32 invw = FX_ONE - w;
        s16 *frame_data = (s16 *)(anim + stride * be_hdr->track.entries[0].idx);
        Re2PartsWork *dst = &parts[1];
        s32 idx;
        i = num - 1;
        idx = 3;
        while (1) {
                        s16 *fp;
            s32 px, py, pz, bx, by, bz;
            s16 vx, vy, vz;
            if (--i == -1) break;
            fp = &frame_data[idx];
            px = dst->local_tx * invw;
            vx = *fp++;
            bx = vx * w;
            py = dst->local_ty * invw;
            vy = *fp++;
            by = vy * w;
            pz = dst->local_tz * invw;
            vz = *fp;
            idx += 3;
            dst->local_tx = (px + bx) >> FX_SHIFT;
            bz = vz * w;
            dst->local_ty = (py + by) >> FX_SHIFT;
            dst->local_tz = (pz + bz) >> FX_SHIFT;
            dst++;
        }
        bidx++;
    } while (--cnt != 0);
}

void morph_anim_eval_verts_only(Re2Actor *actor, void *target_ptr, void *unused_param, MorphBlendTrack *blend_track) {
    s32 pad[2];
    s32 i = 1;
    s32 base;
    s32 a = blend_track->base_offset;
    s32 b = (s32)RE2_PTR_ADDR(RE2_PTR_GET(actor->morph_data, void));
    s32 t = a + b;
    s32 cnt;
    u32 step, off;
    s32 k;
    base = (s32)((u32)t | (((u32)t << 1) & 1U));
    morph_anim_apply_base_verts((Re2Actor *)target_ptr, RE2_PTR(s16, t));
    k = FX_ONE;
    cnt = blend_track->track.hdr.blend_count;
    step = blend_track->frame_stride >> i;
    off = step;
loop:
    {
        s16 v = i[blend_track->track.entries].w;
        s32 d = k - v;
        if (v != 0) {
            morph_anim_blend_target_verts((Re2Actor *)target_ptr, RE2_PTR(s16, base + off * 2), d, v);
        }
    }
    off += step;
    cnt--;
    i++;
    if (cnt != 0) goto loop;
    if ((off << 1) & 1U) { s32 q = RE2_PTR(s32, off)[10]; a = RE2_PTR(s32, off)[11]; RE2_PTR(s32, off)[12] = q; RE2_PTR(s32, off)[13] = a; t = RE2_PTR(s32, off)[16]; RE2_PTR(s32, off)[17] = t; RE2_PTR(s32, off)[0] = i; RE2_PTR(s32, off)[1] = i; RE2_PTR(s32, off)[2] = i; RE2_PTR(s32, off)[3] = i; RE2_PTR(s32, off)[4] = (s32)RE2_PTR_ADDR(target_ptr); RE2_PTR(s32, off)[5] = (s32)RE2_PTR_ADDR(target_ptr); RE2_PTR(s32, off)[6] = (s32)step; }
}
