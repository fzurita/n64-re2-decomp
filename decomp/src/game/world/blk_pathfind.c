/* game/world/blk_pathfind.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define BLK_LOS_TIMER_MASK      BIT_MASK_7
#define BLK_LOS_TIMER_RELOAD    7
#define BLK_LOS_LOCK_BIT        S8_SIGN_BIT
#define BLK_STATE_HAS_LOS       0x800
#define BLK_LOS_RAY_DIST        0x2000
#define BLK_PATH_DIRECT_CHASE   0x1000
#define BLK_PATH_NO_PATHFIND    0x4000
#define BLK_STACK_MAX_DEPTH     16
#define BLK_STACK_PT_MAX        18
#define BLK_PORTAL_MARGIN       0x320
#define BLK_STEEP_SLOPE_THRESH  0x2711

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VecS32;
typedef struct {
    u8 pad0[0x4C];
    u8 world_mtx[0x12C];
} BlkActorPart;
typedef struct {
    u8 pad0[0x2A];
    s16 pos_x;
    u8 pad2C[6];
    s16 pos_z;
    u8 pad34[0x176];
    u16 path_flags;
    u8 pad1AC[0x40];
    u8 los_timer;
    u8 pad1ED[3];
    u16 state_flags;
    u8 pad1F2[0x42];
    F5_PTR_CELL(BlkActorPart) parts;
    u8 pad238[0x25];
    u8 los_part_idx;
    u8 pad25E[2];
    s16 dest_x;
    s16 dest_z;
} BlkEnemyActor;
typedef struct {
    u32 header;
    s16 v[2][2];
} BlkZoneArea;
typedef struct {
    u8 pad0[0x38];
    F5_PTR_CELL(BlkZoneArea) zone_table;
} BlkRoomData;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(BlkRoomData) room_data;
    u8 pad18280[8];
    F5_PTR_CELL(BlkEnemyActor) cur_enemy;
    u8 pad1828C[0x1A28];
    F5_PTR_CELL(BlkActorPart) player_parts;
    u8 pad19CB8[0x25];
    u8 player_los_part_idx;
} BlkGameState;
typedef struct {
    u8 pad[0x38];
    F5_PTR_CELL(u16) zone_count_ptr;
} BlkRoomZoneCount;
typedef struct {
    u8 pad[0x1827C];
    F5_PTR_CELL(BlkRoomZoneCount) room_data;
} BlkRandGameState;
typedef struct { u16 x0, y0, x1, y1, p0, p1; } Rect;
typedef struct { u16 count, pad, x0, y0, x1, y1; } SRect;
typedef struct { u8 pad[0x38]; F5_PTR_CELL(SRect) zone_table; } BlkRoomZones;
typedef struct { u8 pad[0x1827C]; F5_PTR_CELL(BlkRoomZones) room_data; } BlkFindGameState;
typedef struct {
    s16 x0;
    s16 z0;
    s16 x1;
    s16 z1;
} BlkZoneRect;
typedef struct {
    u16 header_or_pad;
    u16 prev_adj;
    BlkZoneRect rect;
} BlkZoneRawEntry;
typedef struct {
    u8 pad0[0x38];
    F5_PTR_CELL(BlkZoneRawEntry) nodes_tbl;
} BlkRoomNodeData;
typedef struct {
    u8 pad0[0x28];
    s32 x;
    u8 pad2C[4];
    s32 z;
    u8 pad34[0x22C];
    u16 dest_x;
    u16 dest_z;
} BlkSearchActor;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(BlkRoomNodeData) room_data;
    u8 pad18280[8];
    F5_PTR_CELL(BlkSearchActor) cur_enemy;
} BlkSearchGameState;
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

extern u8 g_game_state[];

extern s32 sca_raycast_los(void *, void *, s32, s32);
extern s32 actor_rand_u8(void);
extern s32 gte_sqrt_u32(s32);
extern void gte_vec_cross(VECTOR *, VECTOR *, VECTOR *);
s32 blk_path_find_zone_at_pos(s16 pos_x, s16 pos_z);
void blk_path_search_shortest(s32 start_zone, u8 goal_zone, s16 goal_x, s16 goal_z);

s32 blk_path_update_enemy_route(BlkEnemyActor *actor, VecS32 *target_pos, u8 forced_zone, u8 use_forced_zone) {
    u32 r1, r2;
    s32 tx, tz;

    if ((actor->los_timer & BLK_LOS_TIMER_MASK) == 0) {
        actor->los_timer |= BLK_LOS_TIMER_RELOAD;
    }
    actor->los_timer--;
    if (!(actor->los_timer & BLK_LOS_LOCK_BIT)) {
        actor->state_flags &= ~BLK_STATE_HAS_LOS;
        if (sca_raycast_los(F5_PTR_GET(actor->parts, BlkActorPart)[actor->los_part_idx].world_mtx, F5_PTR_GET(((BlkGameState *)g_game_state)->player_parts, BlkActorPart)[((BlkGameState *)g_game_state)->player_los_part_idx].world_mtx, BLK_LOS_RAY_DIST, 1) == 0) {
            actor->state_flags |= BLK_STATE_HAS_LOS;
        }
    }
    if (actor->path_flags & BLK_PATH_DIRECT_CHASE) {
        actor->dest_x = target_pos->x;
        actor->dest_z = target_pos->z;
        return 2;
    }
    if (actor->path_flags & BLK_PATH_NO_PATHFIND) {
        return 2;
    }
    if (actor->los_timer & BLK_LOS_LOCK_BIT) {
        return 2;
    }
    r1 = (u8)blk_path_find_zone_at_pos(actor->pos_x, actor->pos_z);
    if (target_pos != NULL) {
        tx = target_pos->x;
        tz = target_pos->z;
    }
    r2 = (u8)blk_path_find_zone_at_pos(tx, tz);
    if (r1 == INVALID_IDX_U8 || r2 == INVALID_IDX_U8) {
        if (use_forced_zone == 0) {
            return 0;
        }
    }
    if (use_forced_zone != 0) {
        BlkZoneArea *a;
        s16 *p;
        r2 = forced_zone;
        a = &F5_PTR_GET(F5_PTR_GET(((BlkGameState *)g_game_state)->room_data, BlkRoomData)->zone_table, BlkZoneArea)[r2];
        p = &a->v[0][0];
        tx = (a->v[0][0] + p[2]) >> 1;
        tz = (p[1] + p[3]) >> 1;
    }
    if (r1 == r2) {
        actor->dest_x = tx;
        actor->dest_z = tz;
        return 1;
    }
    if (F5_PTR_GET(((BlkGameState *)g_game_state)->cur_enemy, BlkEnemyActor)->los_timer != 0) {
        return 2;
    }
    blk_path_search_shortest(r1, r2, tx, tz);
    return 1;
}

u32 blk_path_pick_random_zone(void) {
    u16 n = *F5_PTR_GET(F5_PTR_GET(((BlkRandGameState *)g_game_state)->room_data, BlkRoomZoneCount)->zone_count_ptr, u16);
    if (n == 0) {
        return INVALID_IDX_U8;
    }
    return (u32)(actor_rand_u8() & BYTE_MASK) % n;
}

s32 blk_path_find_zone_at_pos(s16 pos_x, s16 pos_z) {
    SRect *tbl = F5_PTR_GET(F5_PTR_GET(((BlkFindGameState *)g_game_state)->room_data, BlkRoomZones)->zone_table, SRect);
    u16 i = tbl->count;
    Rect *p = (Rect *)&tbl[i].x0;
    do {
        u16 w; u32 dx, ww;
        p--;
        i--;
        w = p->x1 - p->x0;
        dx = (u16)(pos_x - p->x0);
        do { do { do { ww = w; } while (0); } while (0); } while (0);
        if (dx < ww) {
            u16 h = p->y1 - p->y0;
            u32 dy = (u16)(pos_z - p->y0);
            u32 hh;
            do { do { do { hh = h; } while (0); } while (0); } while (0);
            if (dy < hh) {
                return i;
            }
        }
    } while (i != 0);
    return INVALID_IDX_U8;
}

void blk_path_search_shortest(s32 start_zone, u8 goal_zone, s16 goal_x, s16 goal_z) {
    u16 stack_adj[BLK_STACK_MAX_DEPTH];
    u16 stack_vis[BLK_STACK_MAX_DEPTH];
    u16 stack_dist[BLK_STACK_MAX_DEPTH];
    Pt16 stack_pt[BLK_STACK_PT_MAX];
    u8 stack_node[BLK_STACK_MAX_DEPTH];
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    u8 stack_axis[BLK_STACK_MAX_DEPTH];
    Seg16 stack_seg[BLK_STACK_MAX_DEPTH];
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
    BlkZoneRawEntry *tbl;
    BlkSearchActor *actor;
    s16 mx;
    s16 mz;
    s32 off_x;
    s32 off_z;
    s32 pad = BLK_PORTAL_MARGIN;
    u16 init_adj;
    s16 init_x;
    s16 init_z;
    s32 total;
    BlkZoneRect *a;
    BlkZoneRect *b;

    tbl = F5_PTR_GET(F5_PTR_GET(((BlkSearchGameState *)g_game_state)->room_data, BlkRoomNodeData)->nodes_tbl, BlkZoneRawEntry);
    actor = F5_PTR_GET(((BlkSearchGameState *)g_game_state)->cur_enemy, BlkSearchActor);
    target_mask = 1 << goal_zone;
    p_adj = stack_adj;
    p_vis = stack_vis;
    p_dist = stack_dist;
    p_pt = stack_pt;
    p_seg = stack_seg;
    p_axis = stack_axis;
    cur = start_zone;
    best_dist = S32_MAX_VAL;
    depth = 0;
    init_adj = (&tbl[start_zone & BYTE_MASK])[1].prev_adj;
    init_x = actor->x;
    init_z = actor->z;
    stack_vis[0] = 1 << (start_zone & BYTE_MASK);
    stack_dist[0] = 0;
    p_pt->x = init_x;
    p_pt->z = init_z;
    stack_node[0] = start_zone;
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
            cur = stack_node[depth & BYTE_MASK];
            p_axis--;
        } else if (target_mask & *p_adj) {
            BlkZoneRawEntry *a_raw = &tbl[cur & BYTE_MASK];
            BlkZoneRawEntry *b_raw = &tbl[goal_zone];
            s32 az0, az1, bz0, bz1, dz;
            s32 sx0, sz0, sx1, sz1;
            u8 axis;
            s32 dx1, dz1, dx2, dz2;
            s32 d1;

            a = &a_raw->rect;
            b = &b_raw->rect;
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
                sx0 = a_raw->rect.x0;
                if (sx0 < b_raw->rect.x0) {
                    sx0 = b_raw->rect.x0;
                }
                sx1 = a->x1;
                if (b->x1 < sx1) {
                    sx1 = b->x1;
                }
                mx = (u32)(sx0 + sx1) >> 1;
                axis = 0;
            } else {
                mx = a_raw->rect.x0;
                if (a->x1 == b_raw->rect.x0) {
                    mx = b_raw->rect.x0;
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
            p_pt[2].x = goal_x;
            p_pt[2].z = goal_z;
            dx1 = (p_pt[0].x - mx) >> 3;
            dz1 = (p_pt[0].z - mz) >> 3;
            d1 = gte_sqrt_u32(dx1 * dx1 + dz1 * dz1);
            dx2 = (goal_x - mx) >> 3;
            dz2 = (goal_z - mz) >> 3;
            total = *p_dist + d1 + gte_sqrt_u32(dx2 * dx2 + dz2 * dz2);
            stack_node[(depth & BYTE_MASK) + 1] = goal_zone;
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
            BlkZoneRawEntry *a_raw;
            BlkZoneRawEntry *b_raw;
            s32 az0, az1, bz0, bz1, dz;
            s32 sx0, sz0, sx1, sz1;
            u8 axis;
            s32 dx, dz2;
            u16 vis;

            total = cur & BYTE_MASK;
            cur = 0;
            while (!(((s32)*p_adj >> cur) & 1)) {
                cur++;
            }
            p_dist++;
            p_pt++;
            p_seg++;
            a_raw = &tbl[total];
            a = &a_raw->rect;
            b_raw = &tbl[cur & BYTE_MASK];
            b = &b_raw->rect;
            p_axis++;
            *p_adj &= ~(1 << (cur & BYTE_MASK));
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
                sx0 = a_raw->rect.x0;
                if (sx0 < b_raw->rect.x0) {
                    sx0 = b_raw->rect.x0;
                }
                sx1 = a->x1;
                if (b->x1 < sx1) {
                    sx1 = b->x1;
                }
                mx = (u32)(sx0 + sx1) >> 1;
                axis = 0;
            } else {
                mx = a_raw->rect.x0;
                if (a->x1 == b_raw->rect.x0) {
                    mx = b_raw->rect.x0;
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
            stack_node[depth & BYTE_MASK] = cur;
            vis = p_vis[-1] | (1 << (cur & BYTE_MASK));
            *p_vis = vis;
            *p_adj = (&tbl[cur & BYTE_MASK])[1].prev_adj & ~vis;
        }
    }

    if (best_axis == 0) {
        s32 slope;
        off_x = best_z;
        off_x -= actor->z;
        if (off_x != 0) {
            slope = ((best_x - actor->x) << FX_SHIFT) / off_x;
        } else {
            slope = S32_MAX_VAL;
        }
        if (slope < 0) {
            slope = -slope;
        }
        if (slope >= BLK_STEEP_SLOPE_THRESH) {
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
            slope = ((best_z - actor->z) << FX_SHIFT) / off_x;
        } else {
            slope = S32_MAX_VAL;
        }
        if (slope < 0) {
            slope = -slope;
        }
        if (slope >= BLK_STEEP_SLOPE_THRESH) {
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
    if ((v1.y & S32_SIGN_BIT) != (v2.y & S32_SIGN_BIT)) {
        best_x = best_x2;
        best_z = best_z2;
    }
    actor->dest_x = best_x;
    actor->dest_z = best_z;
}
