/* Merged Pure-C TU: ovl01/game/ovl01_mod_081 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VecS32;
typedef struct {
    u8 pad0[0x4C];
    u8 f4C[0x12C];
} Part653d0;
typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x176];
    u16 f1AA;
    u8 pad1AC[0x40];
    u8 f1EC;
    u8 pad1ED[3];
    u16 f1F0;
    u8 pad1F2[0x42];
    Part653d0 *f234;
    u8 pad238[0x25];
    u8 f25D;
    u8 pad25E[2];
    s16 f260;
    s16 f262;
} Ent653d0;
typedef struct {
    u32 f0;
    s16 v[2][2];
} Area653d0;
typedef struct {
    u8 pad0[0x38];
    Area653d0 *f38;
} Room653d0;
typedef struct {
    u8 pad0[0x1827C];
    Room653d0 *f1827C;
    u8 pad18280[8];
    Ent653d0 *f18288;
    u8 pad1828C[0x1A28];
    Part653d0 *f19CB4;
    u8 pad19CB8[0x25];
    u8 f19CDD;
} S_c76b0;
typedef struct {
    u8 pad[0x38];
    u16 *f38;
} Sub65628;
typedef struct {
    u8 pad[0x1827C];
    Sub65628 *f1827c;
} G800c76b0;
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

extern s32 sca_raycast_los(void *, void *, s32, s32);
extern s32 actor_rand_u8(void);
extern s32 gte_sqrt_u32(s32);
extern void gte_vec_cross(VECTOR *, VECTOR *, VECTOR *);
s32 blk_path_find_zone_at_pos(s16 arg0, s16 arg1);
void blk_path_search_shortest(s32 arg0, u8 arg1, s16 arg2, s16 arg3);

s32 blk_path_update_enemy_route(Ent653d0 *arg0, VecS32 *arg1, u8 arg2, u8 arg3) {
    extern S_c76b0 g_game_state;

    u32 r1, r2;
    s32 tx, tz;

    if ((arg0->f1EC & 0x7F) == 0) {
        arg0->f1EC |= 7;
    }
    arg0->f1EC--;
    if (!(arg0->f1EC & 0x80)) {
        arg0->f1F0 &= ~0x800;
        if (sca_raycast_los(arg0->f234[arg0->f25D].f4C, g_game_state.f19CB4[g_game_state.f19CDD].f4C, 0x2000, 1) == 0) {
            arg0->f1F0 |= 0x800;
        }
    }
    if (arg0->f1AA & 0x1000) {
        arg0->f260 = arg1->x;
        arg0->f262 = arg1->z;
        return 2;
    }
    if (arg0->f1AA & 0x4000) {
        return 2;
    }
    if (arg0->f1EC & 0x80) {
        return 2;
    }
    r1 = (u8)blk_path_find_zone_at_pos(arg0->f2A, arg0->f32);
    if (arg1 != NULL) {
        tx = arg1->x;
        tz = arg1->z;
    }
    r2 = (u8)blk_path_find_zone_at_pos(tx, tz);
    if (r1 == 0xFF || r2 == 0xFF) {
        if (arg3 == 0) {
            return 0;
        }
    }
    if (arg3 != 0) {
        Area653d0 *a;
        s16 *p;
        r2 = arg2;
        a = &g_game_state.f1827C->f38[r2];
        p = &a->v[0][0];
        tx = (a->v[0][0] + p[2]) >> 1;
        tz = (p[1] + p[3]) >> 1;
    }
    if (r1 == r2) {
        arg0->f260 = tx;
        arg0->f262 = tz;
        return 1;
    }
    if (g_game_state.f18288->f1EC != 0) {
        return 2;
    }
    blk_path_search_shortest(r1, r2, tx, tz);
    return 1;
}

u32 blk_path_pick_random_zone(void) {
    extern G800c76b0 g_game_state;

    u16 n = *g_game_state.f1827c->f38;
    if (n == 0) {
        return 0xFF;
    }
    return (u32)(actor_rand_u8() & 0xFF) % n;
}

s32 blk_path_find_zone_at_pos(s16 arg0, s16 arg1) {
    extern Glob g_game_state;

    SRect *tbl = g_game_state.f1827c->f38;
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

void blk_path_search_shortest(s32 arg0, u8 arg1, s16 arg2, s16 arg3) {
    extern Sys65730 g_game_state;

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

    tbl = g_game_state.f1827C->nodes_tbl;
    actor = g_game_state.f18288;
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
            d1 = gte_sqrt_u32(dx1 * dx1 + dz1 * dz1);
            dx2 = (arg2 - mx) >> 3;
            dz2 = (arg3 - mz) >> 3;
            total = *p_dist + d1 + gte_sqrt_u32(dx2 * dx2 + dz2 * dz2);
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
    gte_vec_cross(&v1, &v0, &v1);
    gte_vec_cross(&v2, &v0, &v2);
    if ((v1.y & 0x80000000) != (v2.y & 0x80000000)) {
        best_x = best_x2;
        best_z = best_z2;
    }
    actor->f260 = best_x;
    actor->f262 = best_z;
}
