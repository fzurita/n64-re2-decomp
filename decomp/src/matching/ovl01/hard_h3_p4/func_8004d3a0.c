typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 pad0C[8];
    s16 f14;
    u16 r;
    u16 f18;
    u16 h;
    u8 pad1C[4];
} Col4D3A0;

typedef struct {
    s32 flags;
    u8 pad04[8];
    u8 f0C;
    u8 f0D;
    u8 pad0E[0x1A];
    s32 x;
    s32 y;
    s32 z;
    s16 old_x;
    s16 old_y;
    s16 old_z;
    u8 pad3A[0xE6];
    Col4D3A0 col[11];
    u8 pad280[4];
    s32 count;
} Obj4D3A0;

extern s32 func_80040bb4(s32);

extern s32 D_80139b90;
extern s32 D_80139b94;
extern s32 D_80139b98;

s32 func_8004d3a0(Obj4D3A0 *a0, Obj4D3A0 *a1) {
    Col4D3A0 *c0;
    Col4D3A0 *c1;
    s32 dist;
    s32 rsum;
    s32 dx;
    s32 dz;
    s32 dy;
    s32 hsum;
    s32 push_x;
    s32 push_z;
    s32 r0;

    if ((a0->flags | a1->flags) & 2) {
        return 0;
    }
    if ((a0->flags & a1->flags) & 0x1000) {
        return 0;
    }
    if (a1->flags & 4) {
        return 0;
    }
    c0 = a0->col;
    D_80139b90 = 0;
    D_80139b94 = a0->count;
outer_loop:
    if (--D_80139b94 < 0) {
        goto exit_outer;
    }
    c1 = a1->col;
    r0 = c0->r;
    D_80139b98 = a1->count;
inner_loop:
    if (--D_80139b98 < 0) {
        goto next_outer;
    }
    rsum = r0 + c1->r;
    dx = c1->x - c0->x;
    if ((u32)(dx + rsum) <= (u32)(rsum * 2)) {
        dz = c1->z - c0->z;
        if ((u32)(dz + rsum) <= (u32)(rsum * 2)) {
            dist = func_80040bb4(dx * dx + dz * dz);
            rsum -= dist;
            if (rsum > 0) {
                hsum = c1->h + c0->h;
                dy = c1->y - c0->y;
                if (-hsum < dy && dy < hsum) {
                    dist++;
                    push_x = (dx * rsum) / dist;
                    push_z = (dz * rsum) / dist;
                    dy = (a1->old_y + c1->f14) - c0->y;
                    if (-hsum >= dy || dy >= hsum) {
                        if ((a1->old_x < a0->x && a0->x < a1->x) || (a0->x < a1->old_x && a1->x < a0->x)) {
                            s32 s;
                            push_x = -(dx * rsum) / dist;
                            do { do { s = r0 * 2; } while (0); } while (0);
                            if (push_x <= 0) {
                                s = -s;
                            }
                            push_x = s - push_x;
                        }
                        if ((a1->old_z < a0->z && a0->z < a1->z) || (a0->z < a1->old_z && a1->z < a0->z)) {
                            s32 s;
                            push_z = -(dz * rsum) / dist;
                            s = r0 * 2;
                            if (push_z <= 0) {
                                s = -s;
                            }
                            do { do { push_z = s - push_z; } while (0); } while (0);
                        }
                    }
                    if (a0->flags & 0x100000) {
                        s32 ax = push_x < 0 ? -push_x : push_x;
                        s32 az;
                        if (ax > 100) {
                            if (push_x < 0) {
                                push_x = -100;
                            } else {
                                push_z = 100;
                            }
                        }
                        az = push_z < 0 ? -push_z : push_z;
                        if (az > 100) {
                            if (push_z < 0) {
                                push_z = -100;
                            } else {
                                push_z = 100;
                            }
                        }
                    }
                    D_80139b90 = 1;
                    a1->x += push_x;
                    a1->z += push_z;
                    c1->x += push_x;
                    c1->z += push_z;
                    a1->f0D = a0->f0C;
                }
            }
        }
    }
    c1++;
    goto inner_loop;
next_outer:
    c0++;
    goto outer_loop;
exit_outer:
    return D_80139b90;
}
