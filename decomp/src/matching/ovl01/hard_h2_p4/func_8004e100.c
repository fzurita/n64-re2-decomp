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
    u32 flags;
    u8 pad04[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[2];
    s16 f36;
    u8 pad38[0xE8];
    s32 f120;
    s32 f124;
    s32 f128;
    u16 rx;
    u16 rz;
    u8 pad130[4];
    s16 f134;
    u8 pad136[4];
    u16 ry;
} Obj4e100;

s32 func_8004e100(Obj4e100 *arg0, Obj4e100 *arg1) {
    s32 pad[2];
    s32 dx, dz, dy;
    u32 sx, sz, sy;
    s32 in_y;
    s32 prev_in_y;
    s32 c1, c2;
    s32 old_v, b_v, n_v;
    s32 ytmp, a0_134;

    if ((arg0->flags | arg1->flags) & 0x40) {
        return 0;
    }
    if ((arg0->flags & arg1->flags) & 0x200000) {
        return 0;
    }
    dx = arg1->f120 - arg0->f120;
    dz = arg1->f128 - arg0->f128;
    sx = arg0->rx + arg1->rx;
    sz = arg0->rz + arg1->rz;
    if ((u32)(dx + sx) > sx * 2) {
        return 0;
    }
    if ((u32)(dz + sz) > sz * 2) {
        return 0;
    }
    dy = arg1->f124 - arg0->f124;
    sy = arg0->ry + arg1->ry;
    in_y = ((u32)(dy + sy) <= sy * 2);
    if (!in_y) {
        return 0;
    }
    ytmp = arg1->f36 + arg1->f134;
    ytmp -= (arg0->f36 + (a0_134 = arg0->f134));
    prev_in_y = ((u32)(ytmp + sy) <= sy * 2);
    if ((prev_in_y ^ in_y) & in_y) {
        s32 ny = arg0->y + a0_134 - arg1->f134;
        if (dy < 0) {
            ny--;
            ny -= sy;
        } else {
            ny++;
            ny += sy;
        }
        arg1->y = ny;
        if (((u32)arg1 << 1) & 1U) { arg1->x = ytmp + a0_134 + arg0->x + arg0->y + arg0->z + arg1->x; }
        return 1;
    }
    c1 = dx * (s32)sz;
    if (c1 < 0) c1 = -c1;
    c2 = dz * (s32)sx;
    if (c2 < 0) c2 = -c2;
    if (c2 < c1) {
        old_v = arg1->x;
        b_v = arg0->x;
        if (dx < 0) {
            b_v--;
            n_v = b_v - sx;
        } else {
            b_v++;
            n_v = b_v + sx;
        }
        arg1->x = n_v;
        arg1->f120 += n_v - old_v;
    } else {
        old_v = arg1->z;
        b_v = arg0->z;
        if (dz < 0) {
            b_v--;
            n_v = b_v - sz;
        } else {
            b_v++;
            n_v = b_v + sz;
        }
        arg1->z = n_v;
        arg1->f128 += n_v - old_v;
    }
    return 1;
}
