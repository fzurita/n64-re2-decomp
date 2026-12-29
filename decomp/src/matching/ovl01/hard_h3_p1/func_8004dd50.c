typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u32 flags;
    u8 pad4[6];
    s8 f0A;
    u8 pad0B;
    u8 f0C;
    u8 f0D;
    u8 pad0E[0x1A];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[6];
    s16 f3A;
    s16 f3C;
    s16 f3E;
    u8 pad40[0xE0];
    s32 f120;
    s32 f124;
    s32 f128;
    u16 f12C;
    u16 f12E;
    u8 pad130[4];
    s16 f134;
    u16 f136;
    u8 pad138[2];
    u16 f13A;
    u8 pad13C[0x22C];
} Actor4D;

extern Actor4D D_800e18f8[];
extern s32 D_80139bb0;

static inline void add_x(Actor4D *p, s32 dx) {
    if (((u32)dx << 1) & 1U) {
        dx = 0;
    }
    p->f120 += dx;
    p->f28 += dx;
}

static inline void add_z(Actor4D *p, s32 dz) {
    if (((u32)dz << 1) & 1U) {
        dz = 0;
    }
    p->f128 += dz;
    p->f30 += dz;
}

s32 func_8004dd50(Actor4D *arg0, Actor4D *arg1, s32 arg2) {
    s32 sx, sz, dx, dz, dy, sy;
    s32 in_y;
    s32 x1, z1;

    if ((arg0->flags & 0x40) || (arg1->flags & 2)) {
        return 0;
    }
    sz = arg0->f136;
    sx = sz + arg1->f12C;
    sz += arg1->f12E;
    dx = arg1->f120 - arg0->f120;
    dz = arg1->f128 - arg0->f128;
    if ((u32)(dx + sx) > (u32)(sx * 2)) {
        return 0;
    }
    if ((u32)(dz + sz) > (u32)(sz * 2)) {
        return 0;
    }
    dy = arg1->f124 - arg0->f124;
    sy = arg0->f13A + arg1->f13A;
    in_y = (u32)(dy + sy) < (u32)(sy * 2);
    if (!in_y) {
        return 0;
    }
    if (arg2 == 2) {
        return 1;
    }
    arg0->f0A = (s8)(arg1 - D_800e18f8);
    arg1->f0D = arg0->f0C;
    {
        s32 pdy = arg1->f3C - arg0->f3C;
        D_80139bb0 = (u32)(pdy + sy) < (u32)(sy * 2);
        if ((D_80139bb0 ^ in_y) & in_y) {
            if (arg2 != 0) {
                s32 b = arg0->f124 - arg1->f134;
                s32 y = (dy < 0) ? (b - sy) : (b + sy);
                arg1->f2C = y;
                arg1->f124 = y + arg1->f134;
            } else {
                s32 b = arg1->f124 - arg0->f134;
                s32 y;
                if (dy < 0) {
                    b += 1;
                    y = b + sy;
                } else {
                    y = b - sy;
                }
                arg0->f2C = y;
                arg0->f124 = y + arg0->f134;
            }
        } else {
            s32 f3a = arg0->f3A;
            x1 = arg1->f120;
            if ((u32)((x1 - f3a) + sx) > (u32)(sx * 2)) {
                s32 x0 = arg0->f120;
                s32 d = x0 - f3a;
                sx++;
                if (arg2 != 0) {
                    add_x(arg1, ((d < 0) ? (x0 - sx) : (x0 + sx)) - x1);
                } else {
                    add_x(arg0, ((d >= 0) ? (x1 - sx) : (x1 + sx)) - x0);
                }
                return 1;
            }
            {
                s32 f3e = arg0->f3E;
                z1 = arg1->f128;
                if ((u32)((z1 - f3e) + sz) > (u32)(sz * 2)) {
                    s32 z0 = arg0->f128;
                    s32 d = z0 - f3e;
                    sz++;
                    if (arg2 != 0) {
                        add_z(arg1, ((d < 0) ? (z0 - sz) : (z0 + sz)) - z1);
                    } else {
                        add_z(arg0, ((d >= 0) ? (z1 - sz) : (z1 + sz)) - z0);
                    }
                    return 1;
                }
            }
            {
                s32 ax = dx * sz;
                s32 az;
                if (ax < 0) ax = -ax;
                az = dz * sx;
                if (az < 0) az = -az;
                if (az < ax) {
                    sx++;
                    if (arg2 != 0) {
                        s32 x0 = arg0->f120;
                        add_x(arg1, ((dx < 0) ? (x0 - sx) : (x0 + sx)) - x1);
                    } else {
                        s32 x0 = arg0->f120;
                        add_x(arg0, ((dx >= 0) ? (x1 - sx) : (x1 + sx)) - x0);
                    }
                } else {
                    sz++;
                    if (arg2 != 0) {
                        s32 z0 = arg0->f128;
                        add_z(arg1, ((dz < 0) ? (z0 - sz) : (z0 + sz)) - z1);
                    } else {
                        s32 z0 = arg0->f128;
                        add_z(arg0, ((dz >= 0) ? (z1 - sz) : (z1 + sz)) - z0);
                    }
                }
            }
        }
    }
    return 1;
}
