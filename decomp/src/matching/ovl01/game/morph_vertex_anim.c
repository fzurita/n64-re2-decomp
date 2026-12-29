/* ovl01/game/morph_vertex_anim.c (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[10];
} MorphVtx;
typedef struct {
    MorphVtx *vtx;
    u8 pad4[12];
} MorphPart;
typedef struct {
    s32 count;
    MorphPart *parts;
    s32 pad8;
    u32 *table;
} MorphModelView;
typedef struct {
    u8 pad0[0xC8];
    MorphModelView *model;
} MorphTargetObj;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad[0xA];
} MorphBlendVtx;
typedef struct {
    MorphBlendVtx *vtx;
    u8 pad[0xC];
} MorphBlendPart;
typedef struct {
    s32 count;
    MorphBlendPart *items;
    s32 reserved08;
    u32 *vert_table;
} MorphBlendModel;
typedef struct {
    u8 pad[0xC8];
    MorphBlendModel *model;
} MorphBlendTarget;
typedef struct {
    u16 cnt;
    u16 flags;
} MorphGroupHdr;
typedef struct { u8 pad0[4]; s32 count; } MorphActorPartHdr;
typedef struct {
    u8 pad0[0xC4]; MorphActorPartHdr *part_hdr; u8 padC8[0x16C];
    u8 *part_work; u8 pad238[0x20]; u32 *morph_data;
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
    MorphBoneTableHdr *bone_table;
    u8 pad1A8[0x8C];
    u8 *bones;
    u8 pad238[0x20];
    MorphEvalDataHdr *morph_data;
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
    MorphEvalModel *model;
    u8 padCC[0x44];
    u8 part_idx;
    u8 pad111[0xF];
    MorphEvalBlendHdr *blend_hdr;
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
typedef struct { u8 pad0[0x1A4]; MorphBoneCountHdr *bone_hdr; u8 pad1A8[0x234 - 0x1A8]; Part178 *parts; u8 pad238[0x258 - 0x238]; MorphBoneDataHdr *morph_data; } MorphBoneActor;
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
typedef struct { u8 pad0[0x110]; u8 part_idx; u8 pad111[0xF]; BlendHdr *blend_hdr; } MorphBoneTarget;

extern s32 g_morph_anim_init_flag;

void morph_anim_apply_base_verts(MorphTargetObj *arg0, s16 *arg1) {
    MorphVtx *buf[10];
    MorphModelView *c8 = arg0->model;
    u16 *q;
    u32 *p;
    s32 i;
    MorphVtx **dst;
    MorphPart *parts;

    if (c8->table == NULL) {
        return;
    }
    q = (u16 *)c8->table;
    p = (u32 *)q;
    parts = c8->parts;
    i = 0;
    if (c8->count > 0) {
        dst = buf;
        do {
            *dst++ = parts++->vtx;
            i++;
        } while (i < c8->count);
    }
    for (; i < 10; i++) {
        buf[i] = NULL;
    }
    i = *p++;
    q += i * 2 + 2;
    do {
        s32 x = *arg1++;
        s32 y = *arg1++;
        s32 z = *arg1++;
        u32 n = *(u16 *)p;
        p++;
        while (1) {
            u32 tmp = n & 0xFFFF;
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

void morph_anim_blend_target_verts(MorphBlendTarget *arg0, s16 *arg1, s32 arg2, s32 arg3) {
    MorphBlendVtx *ptrs[10];
    MorphBlendModel *sub;
    u32 *hdr;
    u16 *p;
    MorphGroupHdr *gp;
    MorphBlendPart *it;
    s32 i;
    MorphBlendVtx *dst;

    sub = arg0->model;
    hdr = sub->vert_table;
    if (hdr == 0) {
        return;
    }

    p = (u16 *)hdr;
    gp = (MorphGroupHdr *)hdr;
    it = sub->items;
    for (i = 0; i < sub->count; i++) {
        ptrs[i] = it->vtx;
        it++;
    }
    for (; i < 10; i++) {
        ptrs[i] = 0;
    }

    i = *(u32 *)gp;
    gp++;
    {
        s32 off = (i * 4) + 4;
        p = (u16 *)((u8 *)p + off);
    }
    do {
        s32 ax = (*arg1++) * arg3;
        s32 ay = (*arg1++) * arg3;
        s32 az = (*arg1++) * arg3;
        u16 n = gp->cnt;
        gp++;

        if (n != 0) {
            u16 a = *p++;
            u16 b = *p++;
            dst = &ptrs[a][b];
            dst->x = (dst->x * arg2 + ax) >> 12;
            dst->y = (dst->y * arg2 + ay) >> 12;
            dst->z = (dst->z * arg2 + az) >> 12;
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

void morph_anim_init_actor_data(MorphActorInit *arg0, u32 *arg1) {
    u32 *hdr = arg1;
    arg0->morph_data = arg1;
    if (arg1 != NULL && *arg1 != 0) {
        void **slot;
        s32 n;
        s32 bit = 0;
        arg1 += 3;
        slot = (void **)(arg0->part_work + 0x120);
        n = arg0->part_hdr->count;
        do {
            u32 mask = 1U << bit;
            *slot = NULL;
            if (*hdr & mask) {
                s32 cnt;
                s32 j;
                u16 *p0;
                u16 *p1;
                MorphChunkHdr *chunk = (MorphChunkHdr *)arg1;
                *slot = arg1;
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
                arg1 += cnt + 3;
            }
            slot += 0x5E;
            n--;
            bit++;
        } while (n != 0);
    }
}

void morph_anim_eval_part_and_bones(MorphEvalActor *arg0, MorphEvalTarget *arg1) {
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

    if (arg1->model->vert_table == 0) {
        if (g_morph_anim_init_flag == 0) {
            g_morph_anim_init_flag = 1;
        }
        return;
    }
    sub120 = arg1->blend_hdr;
    p258 = arg0->morph_data;
    t = (u32)sub120->base_offset + (u32)p258;
    base = (u16 *)(t | ((t << 1) & 1U));
    morph_anim_apply_base_verts(arg1, (void *)t);

    p1a4 = arg0->bone_table;
    idx = arg1->part_idx;
    tbl = (u8 *)p1a4 + (p1a4->tbl_offset & 0xFFFC);
    entry = *(u32 *)((u32)tbl + (idx << 2));
    rem = ((u16 *)sub120)[5];
    stride = sub120->frame_stride >> 1;
    lp1 = tbl + (entry >> 16);
    list_ptr = (u8 *)((u32)lp1 | (((u32)lp1 << 1) & 1U));
    frames = (u8 *)((u32)p258->frames_offset + (u32)p258);
    limit = p1a4->bone_count;
    bones = (Bone178 *)arg0->bones;

    if (((u32)idx << 1) & 1U) { t = ((u32 *)idx)[26]; ((u32 *)idx)[27] = t; ((u32 *)idx)[0] = idx; ((u32 *)idx)[1] = idx; ((u32 *)idx)[2] = idx; ((u32 *)idx)[3] = idx; ((u32 *)idx)[4] = idx; ((u32 *)idx)[5] = idx; ((u32 *)idx)[6] = idx; ((u32 *)idx)[7] = idx; ((u32 *)idx)[8] = limit; ((u32 *)idx)[9] = limit; ((u32 *)idx)[10] = limit; ((u32 *)idx)[11] = limit; ((u32 *)idx)[12] = limit; ((u32 *)idx)[13] = limit; ((u32 *)idx)[14] = limit; ((u32 *)idx)[15] = limit; }
    if (idx < limit) {
        s32 n;
        n = entry & 0xFFFF;
        count = n | ((n << 1) & 1);
        while (--n != -1) {
            Vec3s *v;
            b = *(u8 *)((u32)lp1 ^ 3);
            bn = &bones[b];
            v = (Vec3s *)((u32)(b * 6) + (u32)frames);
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
        MorphEvalBlendHdr *ep = (MorphEvalBlendHdr *)((u32)(i * 4) + (u32)sub120);
        BlendEntry *be;
        s32 w;
        s32 inv_w;
        s32 m1 = -1;
        do { be = ep->entries; } while (0);
        w = ep->entries[0].w;
        do { do { inv_w = 0x1000 - w; } while (0); } while (0);
        if (w != 0) {
            morph_anim_blend_target_verts(arg1, base + off, inv_w, w);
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
                        b = *(u8 *)((u32)lp ^ 3);
                        bn = &bones[b];
                        vp = (s16 *)(fbase + b * 6);
                        t0 = *vp++;
                        x = bn->x * inv_w + t0 * w;
                        t1 = *vp++;
                        y = bn->y * inv_w + t1 * w;
                        t2 = *vp;
                        bn->x = x >> 12;
                        z = bn->z * inv_w + t2 * w;
                        bn->y = y >> 12;
                        bn->z = z >> 12;
                        lp++;
                    } while (0);
                    goto loop2;
                }
                if (((u32)w << 1) & 1U) { ((u32 *)w)[0] = (u32)lp; ((u32 *)w)[1] = (u32)lp; }
            }
        }
        do { do { do { off += stride; } while (0); } while (0); } while (0);
        do { i++; } while (0);
        do { rem--; } while (0);
        if (rem != 0) {
            goto outer_loop;
        }
    }
    if (((u32)off << 1) & 1U) { *(u32 *)off = (u32)frames; }
}

void morph_anim_eval_bones_only(MorphBoneActor *arg0, MorphBoneTarget *arg1) {
    MorphBoneDataHdr *s258 = arg0->morph_data;
    Part178 *parts = arg0->parts;
    u32 num = arg0->bone_hdr->bone_count;
    u8 *anim = (u8 *)((u32)s258->frames_offset + (u32)s258);
    BlendHdr *hdr = arg1->blend_hdr;
    s32 i;
    s32 cnt;
    s32 bidx = 1;
    s32 stride;
    s32 pad[2];

    if ((u32)(arg1->part_idx + 1) < num) {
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
        s32 invw = 0x1000 - w;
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
            dst->x = (px + bx) >> 12;
            bz = vz * w;
            dst->y = (py + by) >> 12;
            dst->z = (pz + bz) >> 12;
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

void morph_anim_eval_verts_only(MorphVertActor *arg0, s32 arg1, s32 arg2, MorphBlendTrack *arg3) {
    s32 pad[2];
    s32 i = 1;
    s32 base;
    s32 a = arg3->base_offset;
    s32 b = arg0->morph_data_base;
    s32 t = a + b;
    s32 cnt;
    u32 step, off;
    s32 k;
    base = (s32)((u32)t | (((u32)t << 1) & 1U));
    morph_anim_apply_base_verts((MorphTargetObj *)arg1, (s16 *)t);
    k = 0x1000;
    cnt = arg3->track.hdr.blend_count;
    step = arg3->frame_stride >> i;
    off = step;
loop:
    {
        s16 v = i[arg3->track.entries].w;
        s32 d = k - v;
        if (v != 0) {
            morph_anim_blend_target_verts((MorphBlendTarget *)arg1, (s16 *)(base + off * 2), d, v);
        }
    }
    off += step;
    cnt--;
    i++;
    if (cnt != 0) goto loop;
    if ((off << 1) & 1U) { s32 q = ((s32 *)off)[10]; a = ((s32 *)off)[11]; ((s32 *)off)[12] = q; ((s32 *)off)[13] = a; t = ((s32 *)off)[16]; ((s32 *)off)[17] = t; ((s32 *)off)[0] = i; ((s32 *)off)[1] = i; ((s32 *)off)[2] = i; ((s32 *)off)[3] = i; ((s32 *)off)[4] = arg1; ((s32 *)off)[5] = arg1; ((s32 *)off)[6] = (s32)step; }
}
