/* Merged Pure-C TU: ovl01/game/ovl01_mod_183 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct { u16 x0, y0, x1, y1, p0, p1; } Rect;
typedef struct { u16 count, pad, x0, y0, x1, y1; } SRect;
typedef struct { u8 pad[0x38]; SRect *f38; } Room;
typedef struct { u8 pad[0x1827C]; Room *f1827c; } Glob;
typedef struct {
    s16 x0;
    s16 z0;
    s16 x1;
    s16 z1;
    u16 pad08;
    u16 adj;
} Node65730;
typedef struct {
    u8 pad0[0x38];
    u8 *nodes_tbl;
} Cam65730;
typedef struct {
    u8 pad0[0x28];
    s32 x;
    u8 pad2C[4];
    s32 z;
    u8 pad34[0x22C];
    u16 f260;
    u16 f262;
} Actor65730;
typedef struct {
    u8 pad0[0x1827C];
    Cam65730 *f1827C;
    u8 pad18280[8];
    Actor65730 *f18288;
} Sys65730;
typedef struct {
    s16 x;
    s16 z;
} Pt16;
typedef struct {
    s16 x0;
    s16 z0;
    s16 x1;
    s16 z1;
} Seg16;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} VECTOR;

extern s32 func_80040bb4(s32);
extern void func_80040c6c(VECTOR *, VECTOR *, VECTOR *);

s32 func_8006568c(s32 arg0, s32 arg1) {
    extern Glob D_800c76b0;

    SRect *tbl = D_800c76b0.f1827c->f38;
    u16 i = tbl->count;
    Rect *p = (Rect *)&tbl[i].x0;
    do {
        u16 w; u32 dx, ww;
        p--;
        i--;
        w = p->x1 - p->x0;
        dx = (u16)(arg0 - p->x0);
        do { do { do { ww = w; } while (0); } while (0); } while (0);
        if (dx < ww) {
            u16 h = p->y1 - p->y0;
            u32 dy = (u16)(arg1 - p->y0);
            u32 hh;
            do { do { do { hh = h; } while (0); } while (0); } while (0);
            if (dy < hh) {
                return i;
            }
        }
    } while (i != 0);
    return 0xFF;
}

void func_80065730(s32 arg0, u8 arg1, s16 arg2, s16 arg3) {
    extern Sys65730 D_800c76b0;

    u16 stack_adj[16];
    u16 stack_vis[16];
    u16 stack_dist[16];
    Pt16 stack_pt[18];
    u8 stack_node[16];
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    u8 stack_axis[16];
    Seg16 stack_seg[16];
    u16 target_mask;
    s32 best_dist;
    u8 best_axis;
    s32 best_x;
    s32 best_z;
    s32 best_x2;
    s32 best_z2;
    u16 *p_adj;
    u16 *p_vis;
    u16 *p_dist;
    Pt16 *p_pt;
    u8 *p_axis;
    Seg16 *p_seg;
    u8 cur;
    s32 depth;
    u8 *tbl;
    Actor65730 *actor;
    s16 mx;
    s16 mz;
    s32 off_x;
    s32 off_z;
    s32 pad = 0x320;
    u16 init_adj;
    s16 init_x;
    s16 init_z;
    s32 total;
    Node65730 *a;
    Node65730 *b;

    tbl = D_800c76b0.f1827C->nodes_tbl;
    actor = D_800c76b0.f18288;
    target_mask = 1 << arg1;
    p_adj = stack_adj;
    p_vis = stack_vis;
    p_dist = stack_dist;
    p_pt = stack_pt;
    p_seg = stack_seg;
    p_axis = stack_axis;
    cur = arg0;
    best_dist = 0x7FFFFFFF;
    depth = 0;
    init_adj = *(u16 *)(tbl + (arg0 & 0xFF) * 0xC + 0xE);
    init_x = actor->x;
    init_z = actor->z;
    stack_vis[0] = 1 << (arg0 & 0xFF);
    stack_dist[0] = 0;
    p_pt->x = init_x;
    p_pt->z = init_z;
    stack_node[0] = arg0;
    stack_adj[0] = init_adj;

    while (1) {
        if (stack_adj[0] == 0 && p_adj == stack_adj) {
            break;
        }
        if (*p_adj == 0) {
            p_vis--;
            p_adj--;
            p_dist--;
            p_pt--;
            depth--;
            p_seg--;
            cur = stack_node[depth & 0xFF];
            p_axis--;
        } else if (target_mask & *p_adj) {
            u8 *a_raw = tbl + (cur & 0xFF) * 0xC;
            u8 *b_raw = tbl + arg1 * 0xC;
            s32 az0, az1, bz0, bz1, dz;
            s32 sx0, sz0, sx1, sz1;
            u8 axis;
            s32 dx1, dz1, dx2, dz2;
            s32 d1;

            a = (Node65730 *)(a_raw + 4);
            b = (Node65730 *)(b_raw + 4);
            *p_adj &= ~target_mask;
            az1 = a->z1;
            bz0 = b->z0;
            az0 = a->z0;
            bz1 = b->z1;
            dz = az1 - bz0;
            if (az0 == bz1 || dz == 0) {
                mz = a->z0;
                if (dz == 0) {
                    do { mz = a->z1; } while (0);
                }
                sz0 = mz;
                sz1 = mz;
                sx0 = *(s16 *)(a_raw + 4);
                if (sx0 < *(s16 *)(b_raw + 4)) {
                    sx0 = *(s16 *)(b_raw + 4);
                }
                sx1 = a->x1;
                if (b->x1 < sx1) {
                    sx1 = b->x1;
                }
                mx = (u32)(sx0 + sx1) >> 1;
                axis = 0;
            } else {
                mx = *(s16 *)(a_raw + 4);
                if (a->x1 == *(s16 *)(b_raw + 4)) {
                    mx = *(s16 *)(b_raw + 4);
                }
                sx0 = mx;
                sx1 = mx;
                sz0 = az0;
                if (sz0 < bz0) {
                    sz0 = bz0;
                }
                sz1 = az1;
                if (bz1 < sz1) {
                    sz1 = bz1;
                }
                mz = (u32)(sz0 + sz1) >> 1;
                axis = 1;
            }
            p_seg[1].x0 = sx0;
            p_seg[1].z0 = sz0;
            p_seg[1].x1 = sx1;
            p_seg[1].z1 = sz1;
            p_axis[1] = axis;
            p_pt[1].x = mx;
            p_pt[1].z = mz;
            p_pt[2].x = arg2;
            p_pt[2].z = arg3;
            dx1 = (p_pt[0].x - mx) >> 3;
            dz1 = (p_pt[0].z - mz) >> 3;
            d1 = func_80040bb4(dx1 * dx1 + dz1 * dz1);
            dx2 = (arg2 - mx) >> 3;
            dz2 = (arg3 - mz) >> 3;
            total = *p_dist + d1 + func_80040bb4(dx2 * dx2 + dz2 * dz2);
            stack_node[(depth & 0xFF) + 1] = arg1;
            if (total < best_dist) {
                cur = stack_node[1];
                best_x = stack_pt[1].x;
                best_z = stack_pt[1].z;
                best_axis = stack_axis[1];
                best_dist = total;
                v1.x = stack_seg[1].x0;
                v1.z = stack_seg[1].z0;
                v2.x = stack_seg[1].x1;
                v2.z = stack_seg[1].z1;
                best_x2 = stack_pt[2].x;
                best_z2 = stack_pt[2].z;
            }
        } else {
            u8 *a_raw;
            u8 *b_raw;
            s32 az0, az1, bz0, bz1, dz;
            s32 sx0, sz0, sx1, sz1;
            u8 axis;
            s32 dx, dz2;
            u16 vis;

            total = cur & 0xFF;
            cur = 0;
            while (!(((s32)*p_adj >> cur) & 1)) {
                cur++;
            }
            p_dist++;
            p_pt++;
            p_seg++;
            a_raw = tbl + total * 0xC;
            a = (Node65730 *)(a_raw + 4);
            b_raw = tbl + (cur & 0xFF) * 0xC;
            b = (Node65730 *)(b_raw + 4);
            p_axis++;
            *p_adj &= ~(1 << (cur & 0xFF));
            az1 = a->z1;
            bz0 = b->z0;
            az0 = a->z0;
            bz1 = b->z1;
            dz = az1 - bz0;
            if (az0 == bz1 || dz == 0) {
                mz = a->z0;
                if (dz == 0) {
                    do { mz = a->z1; } while (0);
                }
                sz0 = mz;
                sz1 = mz;
                sx0 = *(s16 *)(a_raw + 4);
                if (sx0 < *(s16 *)(b_raw + 4)) {
                    sx0 = *(s16 *)(b_raw + 4);
                }
                sx1 = a->x1;
                if (b->x1 < sx1) {
                    sx1 = b->x1;
                }
                mx = (u32)(sx0 + sx1) >> 1;
                axis = 0;
            } else {
                mx = *(s16 *)(a_raw + 4);
                if (a->x1 == *(s16 *)(b_raw + 4)) {
                    mx = *(s16 *)(b_raw + 4);
                }
                sx0 = mx;
                sx1 = mx;
                sz0 = az0;
                if (sz0 < bz0) {
                    sz0 = bz0;
                }
                sz1 = az1;
                if (bz1 < sz1) {
                    sz1 = bz1;
                }
                mz = (u32)(sz0 + sz1) >> 1;
                axis = 1;
            }
            p_seg->x0 = sx0;
            p_seg->z0 = sz0;
            p_seg->x1 = sx1;
            p_seg->z1 = sz1;
            *p_axis = axis;
            dx = p_pt[-1].x - mx;
            if (dx < 0) {
                dx = -dx;
            }
            dz2 = p_pt[-1].z - mz;
            if (dz2 < 0) {
                dz2 = -dz2;
            }
            depth++;
            p_adj++;
            p_vis++;
            *p_dist = p_dist[-1] + dx + dz2;
            p_pt->x = mx;
            p_pt->z = mz;
            stack_node[depth & 0xFF] = cur;
            vis = p_vis[-1] | (1 << (cur & 0xFF));
            *p_vis = vis;
            *p_adj = *(u16 *)(tbl + (cur & 0xFF) * 0xC + 0xE) & ~vis;
        }
    }

    if (best_axis == 0) {
        s32 slope;
        off_x = best_z;
        off_x -= actor->z;
        if (off_x != 0) {
            slope = ((best_x - actor->x) << 12) / off_x;
        } else {
            slope = 0x7FFFFFFF;
        }
        if (slope < 0) {
            slope = -slope;
        }
        if (slope >= 0x2711) {
            best_z -= pad;
            if (off_x < 0) {
                best_z += pad * 2;
            }
        }
        off_x = pad;
        off_z = 0;
    } else {
        s32 slope;
        off_x = best_x - actor->x;
        if (off_x != 0) {
            slope = ((best_z - actor->z) << 12) / off_x;
        } else {
            slope = 0x7FFFFFFF;
        }
        if (slope < 0) {
            slope = -slope;
        }
        if (slope >= 0x2711) {
            best_x -= pad;
            if (off_x < 0) {
                best_x += pad * 2;
            }
        }
        off_x = 0;
        off_z = pad;
    }
    v0.x = best_x2 - actor->x;
    v0.y = 0;
    v0.z = best_z2 - actor->z;
    v1.x -= actor->x - off_x;
    v1.y = 0;
    v1.z -= actor->z - off_z;
    v2.x -= actor->x + off_x;
    v2.y = 0;
    v2.z -= actor->z + off_z;
    func_80040c6c(&v1, &v0, &v1);
    func_80040c6c(&v2, &v0, &v2);
    if ((v1.y & 0x80000000) != (v2.y & 0x80000000)) {
        best_x = best_x2;
        best_z = best_z2;
    }
    actor->f260 = best_x;
    actor->f262 = best_z;
}
