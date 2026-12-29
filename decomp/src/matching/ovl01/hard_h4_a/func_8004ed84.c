typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u16 a[4];
} Arr4u16;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u16 rx;
    u16 rz;
    s16 ox;
    s16 oz;
    u8 pad14[6];
    u16 h;
} Box4ED84;

typedef struct Actor4ED84 Actor4ED84;
struct Actor4ED84 {
    u32 flags;
    u8 pad04[0x24];
    s32 px;
    u8 pad2C[4];
    s32 pz;
    u8 pad34[6];
    s16 prev_x;
    u8 pad3C[2];
    s16 prev_z;
    u8 pad40[0xE0];
    Box4ED84 box;
    u16 f13C;
    u8 pad13E[0x142];
    Actor4ED84 *f280;
    u8 pad284[0xE4];
};

typedef struct {
    u8 pad0[0x20F48];
    Actor4ED84 *end;
} Sys4ED84;

extern void func_8004f47c(Actor4ED84 *, Box4ED84 *, s32, s32);
extern void func_8004f4e4(Actor4ED84 *, Box4ED84 *, s32, s32);
extern Actor4ED84 *func_8004f54c(Actor4ED84 *, Box4ED84 *);

extern Arr4u16 D_800b8ba0;
extern Sys4ED84 D_800c76b0;
extern Actor4ED84 D_800e18f8[];

void func_8004ed84(Actor4ED84 *arg0, Actor4ED84 *arg1) {
    Arr4u16 arr = D_800b8ba0;
    s32 unused_vec[4];
    Box4ED84 *b0;
    Box4ED84 *b1;
    s32 dx_lim;
    s32 dz_lim;
    s32 dx;
    s32 dz;
    u32 out_flags;
    u32 prev_flags;
    Actor4ED84 *p;
    s32 px, pz;
    s32 f1, f2;

    (void)unused_vec;

    arr.a[0] += *(u16 *)((u8 *)arg0 + 0x136);
    if (arg0->flags & 0x40) {
        return;
    }
    if (arg1->flags & 2) {
        return;
    }
    b0 = &arg0->box;
    arg0->f280 = func_8004f54c(arg0, b0);
    if (arg0->f280 != arg1) {
        return;
    }
    b1 = &arg1->box;
    dz_lim = -(s32)(b0->rx >> 1);
    dx_lim = dz_lim + b1->rx;
    dx = b1->x - b0->x;
    dz_lim += b1->rz;
    dz = b1->z - b0->z;
    out_flags = ((u32)(dx + dx_lim) > (u32)(dx_lim * 2));
    if ((u32)(dz + dz_lim) > (u32)(dz_lim * 2)) {
        out_flags |= 2;
    }
    {
        px = b1->x - (arg0->prev_x + b0->ox);
        pz = b1->z - (arg0->prev_z + b0->oz);
        prev_flags = ((u32)(px + dx_lim) > (u32)(dx_lim * 2));
        if ((u32)(pz + dz_lim) > (u32)(dz_lim * 2)) {
            prev_flags |= 2;
        }
    }
    if (out_flags & 1) {
        p = D_800e18f8;
        while (p < D_800c76b0.end) {
            Box4ED84 *pb;
            if (p == arg1) {
                goto next_p_1;
            }
            if ((p->flags & 0x101) != 0x101) {
                goto next_p_1;
            }
            if (p->flags & 2) {
                goto next_p_1;
            }
            pb = &p->box;
            if ((b1->y - b1->h) != (pb->y - pb->h)) {
                goto next_p_1;
            }
            {
                {
                    u16 rz1 = b1->rz;
                    u16 rz_p = pb->rz;
                    s32 l1 = (rz1 + rz_p) - b0->rx;
                    s32 z_p = pb->z;
                    s32 z1 = b1->z;
                    if ((u32)((z_p - z1) + l1) < (u32)(l1 * 2)) {
                        s32 z0 = b0->z;
                        s32 dz_p = z_p - z0;
                        l1 = rz_p;
                        if ((u32)(dz_p + l1) <= (u32)(l1 * 2)) {
                            s32 x1 = b1->x;
                            s32 x_p = pb->x;
                            s32 diff_x = (x1 - x_p) ^ dx;
                            s32 rx_sum = b1->rx + pb->rx + 0xC8;
                            if ((u32)((x_p - x1) + rx_sum) <= (u32)(rx_sum * 2) && diff_x > 0) {
                                s32 l2;
                                l2 = -(s32)(b0->rz >> 1);
                                l1 = l2 + rz1;
                                l2 += rz_p;
                                f1 = ((u32)((z1 - z0) + l1) < (u32)(l1 * 2));
                                if ((u32)(dz_p + l2) < (u32)(l2 * 2)) {
                                f1 |= 2;
                            }
                            if (f1 == 3) {
                                pz = arg0->prev_z + b0->oz;
                                f1 = ((u32)((z1 - pz) + l1) > (u32)(l1 * 2));
                                if ((u32)((z_p - pz) + l2) > (u32)(l2 * 2)) {
                                    f1 |= 2;
                                }
                                if (f1 != 0) {
                                    func_8004f47c(arg0, b1, dx, dx_lim);
                                }
                                return;
                            }
                            if (prev_flags == 0 && (f1 & 1)) {
                                func_8004f47c(arg0, b1, dx, dx_lim);
                                return;
                            }
                            out_flags = 2;
                            if (f1 == 1) {
                                b1 = pb;
                                func_8004f4e4(arg0, b1, b1->z - z0, dz_lim);
                                return;
                            }
                            {
                                pz = arg0->prev_z + b0->oz;
                                if ((u32)((z1 - pz) + l1) < (u32)(l1 * 2) && (u32)((pb->z - pz) + l2) < (u32)(l2 * 2)) {
                                    func_8004f4e4(arg0, b1, dz, dz_lim);
                                    return;
                                }
                                if ((dz ^ (z1 - pb->z)) < 0) {
                                    func_8004f47c(arg0, b1, dx, dx_lim);
                                }
                            }
                        }
                    }
                }
                }
            }
        next_p_1:; p++;
        }
    }
    if (out_flags & 2) {
        p = D_800e18f8;
        while (p < D_800c76b0.end) {
            Box4ED84 *pb;
            if (p == arg1) {
                goto next_p_2;
            }
            if ((p->flags & 0x101) != 0x101) {
                goto next_p_2;
            }
            if (p->flags & 2) {
                goto next_p_2;
            }
            pb = &p->box;
            if ((b1->y - b1->h) != (pb->y - pb->h)) {
                goto next_p_2;
            }
            {
                {
                    u16 rx1 = b1->rx;
                    u16 rx_p = pb->rx;
                    u16 rx0 = b0->rx;
                    s32 l1 = (rx1 + rx_p) - rx0;
                    s32 x_p = pb->x;
                    s32 x1 = b1->x;
                    if ((u32)((x_p - x1) + l1) < (u32)(l1 * 2)) {
                        s32 x0 = b0->x;
                        s32 dx_p = x_p - x0;
                        l1 = rx_p;
                        if ((u32)(dx_p + l1) <= (u32)(l1 * 2)) {
                            s32 z1 = b1->z;
                            s32 z_p = pb->z;
                            s32 diff_z = (z1 - z_p) ^ dz;
                            s32 rz_sum = b1->rz + pb->rz + 0xC8;
                            if ((u32)((z_p - z1) + rz_sum) <= (u32)(rz_sum * 2) && diff_z > 0) {
                                s32 l2;
                                l2 = -(s32)(rx0 >> 1);
                                l1 = l2 + rx1;
                                l2 += rx_p;
                                f2 = ((u32)((x1 - x0) + l1) < (u32)(l1 * 2));
                                if ((u32)(dx_p + l2) < (u32)(l2 * 2)) {
                                f2 |= 2;
                            }
                            if (f2 == 3) {
                                px = arg0->prev_x + b0->ox;
                                f2 = ((u32)((x1 - px) + l1) < (u32)(l1 * 2));
                                if ((u32)((x_p - px) + l2) < (u32)(l2 * 2)) {
                                    f2 |= 2;
                                }
                                if (f2 != 3) {
                                    func_8004f4e4(arg0, b1, dz, dz_lim);
                                }
                                return;
                            }
                            if (prev_flags == 0 && (f2 & 1)) {
                                func_8004f4e4(arg0, b1, dz, dz_lim);
                                return;
                            }
                            out_flags = 1;
                            if (f2 == 1) {
                                func_8004f47c(arg0, pb, pb->x - x0, dx_lim);
                                return;
                            }
                            {
                                px = arg0->prev_x + b0->ox;
                                if ((u32)((x1 - px) + l1) < (u32)(l1 * 2) && (u32)((pb->x - px) + l2) < (u32)(l2 * 2)) {
                                    func_8004f47c(arg0, b1, dx, dx_lim);
                                    return;
                                }
                                if ((dx ^ (x1 - pb->x)) < 0) {
                                    func_8004f4e4(arg0, b1, dz, dz_lim);
                                }
                            }
                        }
                    }
                }
                }
            }
        next_p_2:; p++;
        }
    }
    if (((u32)dz << 1) & 1U) {
        if (dz) { s32 t0, t1; f1 = D_800e18f8[0].flags; t0 = D_800e18f8[0].px; t1 = D_800e18f8[0].pz; D_800e18f8[0].px = (t0 ^ t1) + f1; } else { s32 t0, t1; f2 = D_800e18f8[0].flags; t0 = D_800e18f8[0].px; t1 = D_800e18f8[0].pz; D_800e18f8[0].px = (t0 ^ t1) + f2; }
    }
    out_flags &= prev_flags ^ out_flags;
    if (out_flags & 1) {
        s32 old_x = arg0->px;
        s32 base = b1->x - b0->ox;
        s32 new_x;
        if (dx >= 0) {
            new_x = base - dx_lim;
        } else {
            new_x = base + dx_lim;
        }
        arg0->px = new_x;
        b0->x += new_x - old_x;
    }
    if (out_flags & 2) {
        s32 old_z = arg0->pz;
        s32 base = b1->z - b0->oz;
        s32 new_z;
        if (dz >= 0) {
            new_z = base - dz_lim;
        } else {
            new_z = base + dz_lim;
        }
        arg0->pz = new_z;
        b0->z += new_z - old_z;
    }
    arg0->f280 = func_8004f54c(arg0, b0);
}
