/* Merged Pure-C TU: ovl01/game/ovl01_mod_186 (27 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x120];
    s32 f120;
    s32 f124;
    s32 f128;
    u16 f12C;
    u16 f12E;
    u8 pad130[0x1B4 - 0x130];
    s16 f1B4;
    s16 f1B6;
} Obj66ec8;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} Box66ec8;
typedef struct {
    u8 pad0[0x120];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x88];
    s16 f1B4;
    s16 f1B6;
} Arg67028;
typedef struct {
    u8 pad0[0x120];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x88];
    s16 f1B4;
    s16 f1B6;
} Actor67;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} Rect67;
typedef struct {
    u8 pad0[0x120];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x88];
    u16 f1B4;
    u16 f1B6;
} Actor67_u4;
typedef struct {
    u16 x;
    u16 z;
    u16 w;
    u16 d;
} ColBox67;
typedef struct {
    u8 pad0[0x120];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x88];
    s16 f1B4;
    s16 f1B6;
} Actor67EE0;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} Rect67EE0;
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} S_arg0;
typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u16 unk6;
} S_arg2;
typedef struct {
    u8 pad00[0x120];
    s32 x;
    s32 y;
    s32 z;
    u8 pad12C[0x10];
    s16 dx;
    s16 dz;
    u8 pad140[0x74];
    s16 old_x;
    s16 old_z;
} Actor;
typedef struct {
    u16 x;
    u16 z;
    u16 w;
    u16 d;
} ColBox;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Pos3;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 d;
} Box8e4c;
typedef struct {
    u8 pad0[0x120];
    s32 f120;
    s32 f124;
    s32 f128;
} S_arg0_u12;
typedef struct {
    s16 f0;
    s16 f2;
    u16 f4;
} S_arg2_u12;
typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
} S691c0A;
typedef struct {
    s16 f00;
    s16 f02;
    u16 f04;
} S691c0B;
typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; } Rect_69228;
typedef struct { u8 pad0[0x120]; s32 f120; } Obj_69228;
typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; } Rect_69338;
typedef struct { s32 f0; } Obj_69338;
typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; } Rect_6944c;
typedef struct { u8 pad0[0x128]; s32 f128; } Obj_6944c;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
} Rect4;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} ObjA0;
typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0xF0];
    s32 f120;
    u8 pad124[4];
    s32 f128;
    u8 pad12C[0x12];
    s16 f13E;
    u8 pad140[0x62];
    s8 f1A2;
    u8 pad1A3[0x11];
    s16 f1B4;
    s16 f1B6;
} S_obj;
typedef struct {
    s16 f0;
    s16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
} S_col;
typedef struct {
    u32 flags;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 pad07[0x119];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0xC8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    u8 f206;
} Obj69854;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
    u16 f08;
    u16 f0A;
} Box69854;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0xF8];
    s32 f128;
    u8 pad12C[0x12];
    s16 f13E;
} Arg069aa8;
typedef struct {
    s16 f00;
    s16 f02;
    u16 f04;
    u16 f06;
} Arg269aa8;
typedef struct {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
    u16 pad8;
    u16 flags;
} Rect_69c60;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 d;
    u16 f8;
    u16 flags;
} Box9dac;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
    u16 attr;
    u16 floor;
    u32 mask;
} ScaEntry;
typedef struct {
    s16 cx;
    s16 cz;
    s32 count;
    s32 base_y;
    s32 padC;
} ScaHead;
typedef struct {
    u8 pad0[0x20];
    ScaHead *f20;
} StagePtr;
typedef struct {
    u32 f0;
    u8 pad4[0x24];
    Vec3i pos;
    u8 pad34[0xF0];
    s32 f124;
    u8 pad128[0x12];
    u16 f13A;
    u8 pad13C[0x22C];
} Obj69;
typedef struct {
    u8 pad0[0x1827C];
    StagePtr *f1827C;
    u8 pad18280[0x8CC8];
    Obj69 *f20F48;
} GlobalC76B0_u24;
typedef struct {
    u8 pad0[0xF48];
    Obj69 *fF48;
} GlobalE76B0;
typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u16 unk6;
} S_arg1;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} Box6a4d0;

extern Obj69 D_800e18f8[];
extern GlobalE76B0 D_800e76b0;
extern s32 D_80112708;
extern s32 D_8011270c;
extern s32 D_80112710;
extern s32 D_80112714;
extern s16 D_80139e42;

extern s32 func_80066e28(Obj66ec8 *, s32, Box66ec8 *);
extern s32 func_8004f774(Vec3i *, Obj69 *, s32, s32);
extern void func_80050eb8(Obj69 *);
extern s32 func_800667b0(s32, s32, s16, s16);
extern u16 func_8006a6c8(s32, s32, s32, s32, s32, s32);
extern u32 func_8006a75c(s32);
extern u32 func_8006a7ec(s32);
s32 func_80069c60(s32 arg0, s32 arg1, s32 arg2, Rect_69c60 *arg3);

s32 func_80066ec8(Obj66ec8 *arg0, s32 arg1, Box66ec8 *arg2) {
    u32 w = arg0->f12C * 2 + arg2->w;
    u32 h = arg0->f12E * 2 + arg2->h;
    u32 dx;
    u32 dz;
    u32 flg;
    s32 d;

    dx = (arg0->f1B4 + arg0->f12C) - arg2->x;
    flg = (dx >= w) << 1;
    dz = (arg0->f1B6 + arg0->f12E) - arg2->z;
    flg |= (dz >= h);
    if (dx == (u32)-1 || dx == w + 1) {
        flg = 2;
    }
    if (dz == (u32)-1 || dz == (arg2->h + arg0->f12E * 2 + 1)) {
        flg = 1;
    }
    if (flg == 0) {
        return func_80066e28(arg0, arg1, arg2);
    }
    if (flg & 2) {
        s32 c;
        d = arg0->f120 - arg0->f1B4;
        w = arg0->f12C + (arg2->w >> 1) + 1;
        c = arg2->x + (arg2->w >> 1);
        arg0->f120 = (d >= 0) ? (c - (s32)w) : (c + (s32)w);
    }
    if (flg & 1) {
        s32 c;
        d = arg0->f128 - arg0->f1B6;
        h = arg0->f12E + (arg2->h >> 1) + 1;
        c = arg2->z + (arg2->h >> 1);
        arg0->f128 = (d >= 0) ? (c - (s32)h) : (c + (s32)h);
    }
    return 1;
}

s32 func_80067028(Arg67028 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 flags;
    s32 a, b;

    flags = (u32)(arg2 ^ (arg0->f120 - arg0->f1B4)) >> 31;
    flags |= ((u32)(arg3 ^ (arg0->f128 - arg0->f1B6)) >> 30) & 2;
    switch (flags) {
    case 1:
        if (arg2 < 0) a = -arg2; else a = arg2;
        if (a <= 400) {
            arg0->f120 += arg2;
            return 1;
        }
        goto case3;
    case 2:
        if (arg3 < 0) a = -arg3; else a = arg3;
        if (a <= 400) {
            arg0->f128 += arg3;
            return 1;
        }
    case 3:
    case3:
        if (arg2 < 0) a = -arg2; else a = arg2;
        if (arg3 < 0) b = -arg3; else b = arg3;
        if (a < b) {
            if (arg2 < 0) a = -arg2; else a = arg2;
            if (a > 800) {
                goto reset;
            }
            arg0->f120 += arg2;
        } else {
            if (arg3 < 0) a = -arg3; else a = arg3;
            if (a > 800) {
                goto reset;
            }
            arg0->f128 += arg3;
        }
        return 1;
    default:
        if (arg2 < 0) a = -arg2; else a = arg2;
        if (arg3 < 0) b = -arg3; else b = arg3;
        if (a < b) {
            arg0->f120 += arg2;
        } else {
            arg0->f128 += arg3;
        }
        return 1;
    }
reset:
    arg0->f120 = arg0->f1B4;
    arg0->f128 = arg0->f1B6;
    return 1;
}

s32 func_80067198(Actor67 *arg0, s32 arg1, Rect67 *arg2) {
    s32 r2 = arg1 * 2;
    s32 num = (-r2 - arg2->h) * (arg0->f120 - (arg2->x - arg1));
    s32 line_z = num / (arg2->w + r2);
    s32 rel_z = arg0->f128 - (arg2->h + arg2->z);
    if (line_z < rel_z) {
        s32 x0_18 = (s16)(arg2->x / 18);
        s32 z1_18 = (arg2->h + arg2->z) / 18;
        s32 x1_18 = (arg2->w + arg2->x) / 18;
        s32 z0_18 = (s16)(arg2->z / 18);
        s32 dz18 = z0_18 - z1_18;
        s32 ox_18 = (s16)(arg0->f1B4 / 18);
        s32 dx18 = x1_18 - x0_18;
        s32 oz_18 = (s16)(arg0->f1B6 / 18);

        if (((dz18 * ox_18 - dx18 * oz_18) - x0_18 * z0_18 + x1_18 * z1_18) < 0) {
            if ((u32)(arg0->f120 - arg2->x) < (u32)(arg2->w + arg1) && (u32)(arg0->f128 - arg2->z) < (u32)(arg2->h + arg1)) {
                return func_80066ec8(arg0, arg1, arg2);
            }
            return 1;
        } else {
            s32 dx, push_x, push_z, ax;
            num = rel_z - line_z;
            dx = ((arg2->w + arg1) * num) / (arg2->h + arg1);
            push_x = (dx * num * num) / (dx * dx + num * num);
            push_z = (dx * dx * num) / (dx * dx + num * num);
            ax = push_x < 0 ? -push_x : push_x;
            if (ax <= 400) {
                s32 az = push_z < 0 ? -push_z : push_z;
                if (az <= 400) {
                    s32 side = ((arg0->f120 / 18) - x0_18) * dz18 - ((arg0->f128 / 18) - z1_18) * dx18;
                    arg0->f120 -= push_x;
                    arg0->f128 -= push_z;
                    if (side >= 0) {
                        return 1;
                    }
                }
            }
            arg0->f120 = arg0->f1B4;
            arg0->f128 = arg0->f1B6;
            return 1;
        }
    }
    return 0;
}

s32 func_80067578(void *arg0, s32 arg1, void *arg2) {
    s32 temp_t0;
    u16 temp_t1;

    temp_t0 = arg1 * 2;
    temp_t1 = (*(u16 *)((s8 *)(arg2) + (6)));
    return ((s32) (((*(s32 *)(arg0)) - ((*(s16 *)(arg2)) - arg1)) * (-(s32) temp_t1 - temp_t0)) / (s32) ((*(u16 *)((s8 *)(arg2) + (4))) + temp_t0)) < ((*(s32 *)((s8 *)(arg0) + (8))) - ((*(s16 *)((s8 *)(arg2) + (2))) + temp_t1 + arg1));
}

s32 func_800675f4(Actor67_u4 *arg0, s32 arg1, ColBox67 *arg2) {
    s16 z1 = arg2->d + arg2->z;
    s16 z0 = arg2->z;
    s16 x0 = arg2->x;
    s32 px = arg0->f120;
    s32 num_z;
    s32 dz;
    s16 x1;
    s32 dx;
    s32 proj;
    s32 pz;
    s32 num_z2;
    s32 num;

    proj = (num = (dz = z1 - (num_z = z0 - arg1)) * (px - x0)) / (dx = ((x1 = arg2->w + arg2->x) + arg1) - x0);
    if (((u32)num << 1) & 1U) { s32 a = (num^1)*(num+3); s32 b = (num^2)*(num+5); s32 c = (num^4)*(num+7); return (a^b) + (b^c) + (a*c) + num; }
    pz = arg0->f128;
    num_z2 = pz - num_z;
    if (((u32)num_z << 1) & 1U) return func_80066ec8((Actor67_u4 *)x0, num_z, NULL);
    if (proj < num_z2) {
        s32 sx0 = (s16)(x0 / 18);
        s32 sz0 = (s16)(z0 / 18);
        s32 sx1 = (s16)(x1 / 18);
        s32 sz1 = (s16)(z1 / 18);
        s32 sdz;
        s32 sdx;
        if (((((sdz = sz1 - sz0) * (s16)((s16)arg0->f1B4 / 18)) - ((sdx = sx1 - sx0) * (s16)((s16)arg0->f1B6 / 18))) - (sx0 * sz1)) + (sx1 * sz0) < 0) {
            if (((u32)(px - (x0 - arg1)) < (u32)(arg2->w + arg1)) && ((u32)(pz - z0) < (u32)(arg2->d + arg1))) {
                if (((u32)arg0 << 1) & 1U) { s32 t = (s32)arg0; t = (t ^ 1) + 3; if (t == 0) return t; }
                return func_80066ec8(arg0, arg1, arg2);
            }
            return 1;
        }
        {
            s32 diff, d2, off_x, off_z, abs_x;
            diff = num_z2 - proj;
            if (((u32)diff << 1) & 1U) { s32 d0 = diff ^ 1; s32 d1 = diff ^ 2; s32 d2 = diff ^ 3; s32 d3 = diff ^ 4; return (d0 + d1) ^ (d2 + d3) ^ diff; }
            d2 = (dx * diff) / dz;
            off_x = (d2 * diff * diff) / ((d2 * d2) + (diff * diff));
            off_z = (d2 * d2 * diff) / ((d2 * d2) + (diff * diff));
            abs_x = off_x < 0 ? -off_x : off_x;
            if (abs_x <= 400) {
                s32 abs_z = off_z < 0 ? -off_z : off_z;
                if (abs_z <= 400) {
                    s32 cross = ((px / 18) - sx0) * sdz - ((pz / 18) - sz0) * sdx;
                    arg0->f120 = px + off_x;
                    arg0->f128 -= off_z;
                    if (cross >= 0) {
                        return 1;
                    }
                }
            }
        }
        arg0->f120 = (s16)arg0->f1B4;
        arg0->f128 = (s16)arg0->f1B6;
        return 1;
    }
    return 0;
}

s32 func_800679f0(void *arg0, s32 arg1, void *arg2) {
    s32 temp_t0;
    u16 temp_a3;
    u16 temp_t1;

    temp_t0 = arg1 * 2;
    temp_a3 = (*(u16 *)((s8 *)(arg2) + (4)));
    temp_t1 = (*(u16 *)((s8 *)(arg2) + (6)));
    return ((s32) (((*(s32 *)(arg0)) - ((*(s16 *)(arg2)) + temp_a3 + arg1)) * -(temp_t1 + temp_t0)) / (s32) -(temp_a3 + temp_t0)) < ((*(s32 *)((s8 *)(arg0) + (8))) - ((*(s16 *)((s8 *)(arg2) + (2))) + temp_t1 + arg1));
}

s32 func_80067a70(Actor67 *arg0, s32 arg1, ColBox67 *arg2) {
    s16 z1 = arg2->d + arg2->z;
    s16 z0 = arg2->z;
    s16 x0 = arg2->x;
    s32 px = arg0->f120;
    s32 num_x;
    s32 dz;
    s16 x1;
    s32 dx;
    s32 proj;
    s32 pz;
    s32 num_z;
    s32 num;

    proj = (num = (dz = (z1 + arg1) - z0) * (px - (num_x = x0 - arg1))) / (dx = (x1 = arg2->w + x0) - num_x);
    if (((u32)num << 1) & 1U) { s32 a = (num^1)*(num+3); s32 b = (num^2)*(num+5); s32 c = (num^4)*(num+7); return (a^b) + (b^c) + (a*c) + num; }
    pz = arg0->f128;
    num_z = pz - z0;
    
    if (num_z < proj) {
        s32 sx0 = (s16)(x0 / 18);
        s32 sz0 = (s16)(z0 / 18);
        s32 sx1 = (s16)(x1 / 18);
        s32 sz1 = (s16)(z1 / 18);
        s32 sdz;
        s32 sdx;
        if (((((sdz = sz1 - sz0) * (s16)(arg0->f1B4 / 18)) - ((sdx = sx1 - sx0) * (s16)(arg0->f1B6 / 18))) - (sx0 * sz1)) + (sx1 * sz0) > 0) {
            if (((u32)(px - x0) < (u32)(arg2->w + arg1)) && ((u32)(pz - (z0 - arg1)) < (u32)(arg2->d + arg1))) {
                return func_80066ec8(arg0, arg1, arg2);
            }
            return 1;
        }
        {
            s32 diff, d2, off_x, off_z, abs_x;
            diff = num_z - proj;
            d2 = (dx * diff) / dz;
            if (((u32)diff << 1) & 1U) { s32 d0 = diff ^ 1; s32 d1 = diff ^ 2; s32 d2 = diff ^ 3; s32 d3 = diff ^ 4; return (d0 + d1) ^ (d2 + d3) ^ diff; }
            off_x = (d2 * diff * diff) / ((d2 * d2) + (diff * diff));
            off_z = (d2 * d2 * diff) / ((d2 * d2) + (diff * diff));
            abs_x = off_x < 0 ? -off_x : off_x;
            if (abs_x <= 400) {
                s32 abs_z = off_z < 0 ? -off_z : off_z;
                if (abs_z <= 400) {
                    s32 cross = ((px / 18) - sx0) * sdz - ((pz / 18) - sz0) * sdx;
                    arg0->f120 = px + off_x;
                    arg0->f128 -= off_z;
                    if (cross <= 0) {
                        return 1;
                    }
                }
            }
        }
        arg0->f120 = arg0->f1B4;
        arg0->f128 = arg0->f1B6;
        return 1;
    }
    return 0;
}

s32 func_80067e6c(void *arg0, s32 arg1, void *arg2) {
    return ((*(s32 *)((s8 *)(arg0) + (8))) - ((*(s16 *)((s8 *)(arg2) + (2))) - arg1)) < ((s32) (((*(s32 *)(arg0)) - ((*(s16 *)(arg2)) - arg1)) * ((*(u16 *)((s8 *)(arg2) + (6))) + (arg1 * 2))) / (s32) ((*(u16 *)((s8 *)(arg2) + (4))) + (arg1 * 2)));
}

s32 func_80067ee0(Actor67EE0 *arg0, s32 arg1, Rect67EE0 *arg2) {
    s16 z2 = arg2->h + arg2->z;
    s16 z1 = arg2->z;
    s16 x1 = arg2->x;
    s32 z2_pad;
    s16 x2;
    s32 dx_span;
    s32 line_z;
    s32 diff_z;
    s32 num;

    line_z = (num = (z1 - (z2_pad = z2 + arg1)) * (arg0->f120 - x1)) / (dx_span = ((x2 = arg2->w + x1) + arg1) - x1);
    if (((u32)num << 1) & 1U) { s32 c0 = num + 1; s32 c1 = num + 2; return c0 + c1 + num; }
    diff_z = arg0->f128 - z2_pad;
    if (diff_z < line_z) {
        s32 rx1 = (s16)(x1 / 18);
        s32 rz2 = (s16)(z2 / 18);
        s32 rx2 = (s16)(x2 / 18);
        s32 rz1 = (s16)(z1 / 18);
        s32 dx_r;
        s32 dz_r;
        if (((((dz_r = rz1 - rz2) * (s16)(arg0->f1B4 / 18)) - ((dx_r = rx2 - rx1) * (s16)(arg0->f1B6 / 18))) - (rx1 * rz1)) + (rx2 * rz2) > 0) {
            if (((u32)(arg0->f120 - (x1 - arg1)) < (u32)(arg2->w + arg1)) &&
                ((u32)(arg0->f128 - (z1 - arg1)) < (u32)(arg2->h + arg1))) {
                return func_80066ec8(arg0, arg1, arg2);
            }
            return 1;
        }
        {
            s32 dz;
            s32 dx;
            s32 adj_x;
            s32 adj_z;
            s32 ax;
            dz = diff_z - line_z;
            if (((u32)dz << 1) & 1U) { s32 t = dz; t = (t ^ 1) + 3; t = (t ^ 2) + 3; t = (t ^ 3) + 3; t = (t ^ 4) + 3; return t + dx_span; }
            dx = (dx_span * dz) / (z2_pad - z1);
            adj_x = (dx * dz * dz) / ((dx * dx) + (dz * dz));
            adj_z = (dx * dx * dz) / ((dx * dx) + (dz * dz));
            ax = adj_x < 0 ? -adj_x : adj_x;
            if (ax <= 400) {
                s32 az = adj_z < 0 ? -adj_z : adj_z;
                if (az <= 400) {
                    s32 cross = ((arg0->f120 / 18) - rx1) * dz_r - ((arg0->f128 / 18) - rz2) * dx_r;
                    arg0->f120 -= adj_x;
                    arg0->f128 -= adj_z;
                    if (cross <= 0) {
                        return 1;
                    }
                }
            }
        }
        arg0->f120 = arg0->f1B4;
        arg0->f128 = arg0->f1B6;
        return 1;
    }
    return 0;
}

s32 func_800682dc(S_arg0 *arg0, s32 arg1, S_arg2 *arg2) {
    return (arg0->unk8 - (arg2->unk2 - arg1)) < (((arg0->unk0 - (arg2->unk0 + arg2->unk4 + arg1)) * (-arg2->unk6 - arg1 * 2)) / (arg2->unk4 + arg1 * 2));
}

s32 func_80068358(Actor *arg0, s32 arg1, ColBox *arg2) {
    s32 az;
    s32 ax;
    u16 w;
    u16 x1;
    u16 d;
    u16 z1;
    s16 x2;
    s16 z2;
    s16 cx;
    s16 cz;
    s32 p1x, p1z, p2x, p2z, ox, oz, d_var, k;
    s32 quad;
    w = arg2->w;
    x1 = arg2->x;
    d = arg2->d;
    z1 = arg2->z;
    az = arg0->z;
    ax = arg0->x;
    x2 = w + x1;
    do { z2 = d + z1; } while (0);
    cx = x1 + (w >> 1);
    cz = z1 + (d >> 1);
    quad = (((u32)(az - cz) >> 30) & 2) | ((u32)(ax - cx) >> 31);

    switch (quad) {
    case 0:
        {
            s32 z2a = z2 + arg1;
            s32 dx_e;
            s32 dz_p;
            d_var = (cz - z2a) * ((ax + arg0->dx) - cx);
            dx_e = (x2 + arg1) - cx;
            d_var /= dx_e;
            dz_p = (az + arg0->dz) - z2a;
            if (dz_p < d_var) {
                d_var = dz_p - d_var;
                {
                s32 abs_x;
                k = (dx_e * d_var) / (z2a - cz);
                ox = (k * d_var * d_var) / ((k * k) + (d_var * d_var));
                oz = (k * k * d_var) / ((k * k) + (d_var * d_var));
                abs_x = (ox < 0) ? -ox : ox;
                if (abs_x < 0x191) {
                    s32 abs_z = (oz < 0) ? -oz : oz;
                    if (abs_z < 0x191) {
                        s32 nz;
                        arg0->x = ax - ox;
                        p1x = (s16)(cx / 18);
                        p1z = (s16)(z2 / 18);
                        p2x = (s16)(x2 / 18);
                        p2z = (s16)(cz / 18);
                        nz = arg0->z - oz;
                        arg0->z = nz;
                        if (((((arg0->x + arg0->dx) / 18) - p1x) * (p2z - p1z)) -
                            ((((nz + arg0->dz) / 18) - p1z) * (p2x - p1x)) <= 0) {
                            return 1;
                        }
                    }
                }
                }
                goto revert;
            }
            goto ret0;
        }

    case 1:
        {
            s32 dz_e = (z2 + arg1) - cz;
            s32 dx_e;
            s32 dz_p;
            d_var = dz_e * ((ax + arg0->dx) - ((s16)x1 - arg1));
            dx_e = cx - ((s16)x1 - arg1);
            d_var /= dx_e;
            dz_p = (az + arg0->dz) - cz;
            if (dz_p < d_var) {
                d_var = dz_p - d_var;
                {
                s32 abs_x;
                k = (dx_e * d_var) / dz_e;
                ox = (k * d_var * d_var) / ((k * k) + (d_var * d_var));
                oz = (k * k * d_var) / ((k * k) + (d_var * d_var));
                abs_x = (ox < 0) ? -ox : ox;
                if (abs_x < 0x191) {
                    s32 abs_z = (oz < 0) ? -oz : oz;
                    if (abs_z < 0x191) {
                                                s32 nz;
                        arg0->x = ax + ox;
                        nz = arg0->z - oz;
                        arg0->z = nz;
                        p1z = (s16)(cz / 18);
                        p2x = (s16)(cx / 18);
                        { s32 bx = (s16)arg2->x; p2z = (s16)(z2 / 18); p1x = (s16)(bx / 18); }
                        if (((((arg0->x + arg0->dx) / 18) - p1x) * (p2z - p1z)) -
                            ((((nz + arg0->dz) / 18) - p1z) * (p2x - p1x)) <= 0) {
                            return 1;
                        }
                    }
                }
                }
                goto revert;
            }
            goto ret0;
        }

    case 2:
        {
            s32 z1a = (s16)z1 - arg1;
            s32 dz_e = cz - z1a;
            s32 dx_e;
            s32 dz_p;
            d_var = dz_e * ((ax + arg0->dx) - cx);
            dx_e = (x2 + arg1) - cx;
            d_var /= dx_e;
            dz_p = (az + arg0->dz) - z1a;
            if (d_var < dz_p) {
                d_var = dz_p - d_var;
                {
                s32 abs_x;
                k = (dx_e * d_var) / dz_e;
                ox = (k * d_var * d_var) / ((k * k) + (d_var * d_var));
                oz = (k * k * d_var) / ((k * k) + (d_var * d_var));
                abs_x = (ox < 0) ? -ox : ox;
                if (abs_x < 0x191) {
                    s32 abs_z = (oz < 0) ? -oz : oz;
                    if (abs_z < 0x191) {
                        s32 nz;
                        arg0->x = ax + ox;
                        nz = arg0->z - oz;
                        arg0->z = nz;
                        p1x = (s16)(cx / 18);
                        p2x = (s16)(x2 / 18);
                        { s32 bz = (s16)arg2->z; p2z = (s16)(cz / 18); p1z = (s16)(bz / 18); }
                        if (((((arg0->x + arg0->dx) / 18) - p1x) * (p2z - p1z)) -
                            ((((nz + arg0->dz) / 18) - p1z) * (p2x - p1x)) < 0) {
                            goto revert;
                        }
                        return 1;
                    }
                }
                }
                goto revert;
            }
            goto ret0;
        }

    case 3:
        {
            s32 z1a = (s16)z1 - arg1;
            s32 dz_e = z1a - cz;
            s32 dx_e;
            s32 dz_p;
            d_var = dz_e * ((ax + arg0->dx) - ((s16)x1 - arg1));
            dx_e = cx - ((s16)x1 - arg1);
            d_var /= dx_e;
            dz_p = (az + arg0->dz) - cz;
            if (d_var < dz_p) {
                d_var = dz_p - d_var;
                {
                s32 abs_x;
                k = (dx_e * d_var) / (cz - z1a);
                ox = (k * d_var * d_var) / ((k * k) + (d_var * d_var));
                oz = (k * k * d_var) / ((k * k) + (d_var * d_var));
                abs_x = (ox < 0) ? -ox : ox;
                if (abs_x < 0x191) {
                    s32 abs_z = (oz < 0) ? -oz : oz;
                    if (abs_z < 0x191) {
                        s32 nz;
                        arg0->x = ax - ox;
                        nz = arg0->z - oz;
                        arg0->z = nz;
                        p1z = (s16)(cz / 18);
                        p1x = (s16)((s16)arg2->x / 18);
                        p2x = (s16)(cx / 18);
                        p2z = (s16)((s16)arg2->z / 18);
                        if (((((arg0->x + arg0->dx) / 18) - p1x) * (p2z - p1z)) -
                            ((((nz + arg0->dz) / 18) - p1z) * (p2x - p1x)) < 0) {
                            goto revert;
                        }
                        return 1;
                    }
                }
                }
                goto revert;
            }
            goto ret0;
        }
    }

revert:
    arg0->x = arg0->old_x;
    arg0->z = arg0->old_z;
    return 1;

ret0:

    return 0;
}

s32 func_80068e4c(Pos3 *arg0, s32 arg1, Box8e4c *arg2) {
    s16 x1;
    s16 z1;
    s16 cx;
    s16 cz;
    s32 dx;
    s32 dz;
    s32 q;
    s32 y;

    x1 = arg2->w + arg2->x;
    z1 = arg2->d + arg2->z;
    cx = arg2->x + (arg2->w >> 1);
    cz = arg2->z + (arg2->d >> 1);
    dz = arg0->z - cz;
    q = ((u32)dz >> 30) & 2;
    dx = arg0->x - cx;

    switch ((s32)(q | ((u32)dx >> 31))) {
        case 0:
            y = (cz - (z1 + arg1)) * dx;
            y /= ((x1 + arg1) - cx);
            if (arg0->z - (z1 + arg1) < y) {
                return 1;
            }
            break;
        case 1:
            y = ((z1 + arg1) - cz) * (arg0->x - (arg2->x - arg1));
            y /= (cx - (arg2->x - arg1));
            if (dz < y) {
                return 1;
            }
            break;
        case 2:
            y = (cz - (arg2->z - arg1)) * dx;
            y /= ((x1 + arg1) - cx);
            if (y < arg0->z - (arg2->z - arg1)) {
                return 1;
            }
            break;
        case 3:
            y = ((arg2->z - arg1) - cz) * (arg0->x - (arg2->x - arg1));
            y /= (cx - (arg2->x - arg1));
            if (y < dz) {
                return 1;
            }
            break;
    }
    return 0;
}

s32 func_80069090(S_arg0_u12 *arg0, s32 arg1, S_arg2_u12 *arg2) {
    extern s32 func_80040bb4(s32);

    u32 half = arg2->f4 >> 1;
    s32 dx = arg0->f120 - (arg2->f0 + half);
    s32 dz = arg0->f128 - (arg2->f2 + half);
    s32 rad = half + arg1;
    s32 dist = func_80040bb4(dx * dx + dz * dz);

    rad -= dist;
    if (rad <= 0) {
        return 0;
    }
    arg0->f120 += ((dx + 8) * rad) / dist;
    arg0->f128 += ((dz + 8) * rad) / dist;
    return 1;
}

s32 func_800691c0(S691c0A *arg0, s32 arg1, S691c0B *arg2) {
    extern s32 func_80040bb4(s32);

    s32 r = arg2->f04 >> 1;
    s32 dx = arg0->f00 - (arg2->f00 + r);
    s32 dy = arg0->f08 - (arg2->f02 + r);
    s32 lim = r + arg1;

    return (lim - func_80040bb4(dx * dx + dy * dy)) > 0;
}

void func_80069228(Obj_69228 *arg0, s32 arg1, Rect_69228 *arg2) {
    extern Rect_69228 D_80139e50;

    u32 code;
    u16 h = arg2->f6;
    code = ((u32)(arg0->f120 - (s16)((arg2->f4 + arg2->f0) - (h >> 1))) >> 30) & 2;
    code |= (u32)(arg0->f120 - (s16)(arg2->f0 + (h >> 1))) >> 31;
    switch (code) {
    case 0:
        D_80139e50.f4 = h;
        D_80139e50.f0 = arg2->f4 + arg2->f0 - arg2->f6;
        D_80139e50.f6 = arg2->f6;
        D_80139e50.f2 = arg2->f2;
        func_80069090(arg0, arg1, &D_80139e50);
        break;
    case 2:
        func_80066ec8(arg0, arg1, arg2);
        break;
    case 3:
        D_80139e50.f4 = h;
        D_80139e50.f0 = arg2->f0;
        D_80139e50.f6 = arg2->f6;
        D_80139e50.f2 = arg2->f2;
        func_80069090(arg0, arg1, &D_80139e50);
        break;
    }
}

s32 func_80069338(Obj_69338 *arg0, s32 arg1, Rect_69338 *arg2) {
    extern Rect_69338 D_80139e50;

    u32 code;
    u16 h = arg2->f6;
    code = ((u32)(arg0->f0 - (s16)((arg2->f4 + arg2->f0) - (h >> 1))) >> 30) & 2;
    code |= (u32)(arg0->f0 - (s16)(arg2->f0 + (h >> 1))) >> 31;
    switch (code) {
    case 0:
        D_80139e50.f4 = h;
        D_80139e50.f0 = arg2->f4 + arg2->f0 - arg2->f6;
        D_80139e50.f6 = arg2->f6;
        D_80139e50.f2 = arg2->f2;
        return func_800691c0(arg0, arg1, &D_80139e50);
    case 2:
        return 1;
    case 3:
        D_80139e50.f4 = h;
        D_80139e50.f0 = arg2->f0;
        D_80139e50.f6 = arg2->f6;
        D_80139e50.f2 = arg2->f2;
        return func_800691c0(arg0, arg1, &D_80139e50);
    }
}

void func_8006944c(Obj_6944c *arg0, s32 arg1, Rect_6944c *arg2) {
    extern Rect_6944c D_80139e50;

    u32 code;
    u16 w = arg2->f4;
    code = ((u32)(arg0->f128 - (s16)((arg2->f6 + arg2->f2) - (w >> 1))) >> 30) & 2;
    code |= (u32)(arg0->f128 - (s16)(arg2->f2 + (w >> 1))) >> 31;
    switch (code) {
    case 0:
        D_80139e50.f6 = w;
        D_80139e50.f2 = arg2->f6 + arg2->f2 - arg2->f4;
        D_80139e50.f4 = arg2->f4;
        D_80139e50.f0 = arg2->f0;
        func_80069090(arg0, arg1, &D_80139e50);
        break;
    case 2:
        func_80066ec8(arg0, arg1, arg2);
        break;
    case 3:
        D_80139e50.f6 = w;
        D_80139e50.f2 = arg2->f2;
        D_80139e50.f4 = arg2->f4;
        D_80139e50.f0 = arg2->f0;
        func_80069090(arg0, arg1, &D_80139e50);
        break;
    }
}

s32 func_8006956c(ObjA0 *arg0, s32 arg1, Rect4 *arg2) {
    extern Rect4 D_80139e50;

    u32 code;

    code = ((u32)(arg0->f8 - (s16)(arg2->f6 + arg2->f2 - (arg2->f4 >> 1))) >> 30) & 2;
    code |= (u32)(arg0->f8 - (s16)(arg2->f2 + (arg2->f4 >> 1))) >> 31;

    switch (code) {
    case 0:
        D_80139e50.f6 = arg2->f4;
        D_80139e50.f2 = (arg2->f6 + arg2->f2) - arg2->f4;
        D_80139e50.f4 = arg2->f4;
        D_80139e50.f0 = arg2->f0;
        return func_800691c0(arg0, arg1, &D_80139e50);
    case 2:
        return 1;
    case 3:
        D_80139e50.f6 = arg2->f4;
        D_80139e50.f2 = arg2->f2;
        D_80139e50.f4 = arg2->f4;
        D_80139e50.f0 = arg2->f0;
        return func_800691c0(arg0, arg1, &D_80139e50);
    }
}

s32 func_80069680(S_obj *arg0, s32 arg1, S_col *arg2) {
    s32 y;
    s32 f2c;

    func_80069c60(arg0->f120, arg0->f128, arg1, arg2);
    f2c = arg0->f2C;
    if (arg2->fA & 0x20) {
        if (arg0->f1B4 < arg2->f0 - arg1 || arg0->f1B4 > arg2->f0 + arg2->f4 + arg1) {
            return func_80066ec8(arg0, arg1, arg2);
        }
        if (arg0->f128 < arg2->f2 || arg0->f128 > arg2->f2 + arg2->f6) {
            arg0->f1A2 = (f2c - 900) / -1800;
            arg0->f2C = -((u8)arg0->f1A2 * 1800);
            return 1;
        }
    } else {
        if (arg0->f1B6 + arg0->f13E < arg2->f2 - arg1 || arg0->f1B6 + arg0->f13E > arg2->f2 + arg2->f6 + arg1) {
            return func_80066ec8(arg0, arg1, arg2);
        }
        if (arg0->f120 < arg2->f0 || arg0->f120 > arg2->f0 + arg2->f4) {
            arg0->f1A2 = (f2c - 900) / -1800;
            arg0->f2C = -((u8)arg0->f1A2 * 1800);
            return 1;
        }
    }
    y = func_80069c60(arg0->f120, arg0->f128, arg1, arg2) - ((arg2->fA >> 6) & 0x1F) * 1800;
    arg0->f2C = y;
    arg0->f1A2 = y / -1800;
    return 1;
}

s32 func_80069854(Obj69854 *arg0, s32 arg1, Box69854 *arg2) {
    extern s32 func_8006b220(Box69854 *);
    extern s32 func_8006b264(Box69854 *);
    extern GlobalC76B0 D_800c76b0;

    u32 kind = arg2->f0A >> 4;
    s32 h;
    s32 steps;

    if (kind & 2) {
        { s32 t = arg2->x + 250; if ((u32)(arg0->f120 - t) > (u32)(arg2->w - 500)) return 0; }
        { s32 t = arg2->z - 650; if ((u32)(arg0->f128 - t) > (u32)(arg2->h + 1300)) return 0; }
    } else {
        { s32 t = arg2->z + 250; if ((u32)(arg0->f128 - t) > (u32)(arg2->h - 500)) return 0; }
        { s32 t = arg2->x - 650; if ((u32)(arg0->f120 - t) > (u32)(arg2->w + 1300)) return 0; }
    }
    h = func_8006b220(arg2) - func_8006b264(arg2);
    steps = h / -1800;
    arg0->f05 = 7;
    if (arg0->f04 == 4) {
        arg0->f05 = 26;
    }
    arg0->f1F6 = steps - 1;
    arg0->f06 = 0;
    arg0->f206 = 0;
    if (kind & 2) {
        if (arg0->f128 - arg2->z < (s32)(arg2->h >> 1)) {
            arg0->f1F4 = 0xC00;
            if (kind & 1) {
                arg0->f206 = 1;
            }
            arg0->f128 = arg2->z - arg1;
        } else {
            arg0->f1F4 = 0x400;
            if (!(kind & 1)) {
                arg0->f206 = 1;
            }
            arg0->f128 = arg2->z + arg2->h + arg1;
        }
    } else {
        if (arg0->f120 - arg2->x < (s32)(arg2->w >> 1)) {
            arg0->f1F4 = 0;
            if (kind & 1) {
                arg0->f206 = 1;
            }
            arg0->f120 = arg2->x - arg1;
        } else {
            arg0->f1F4 = 0x800;
            if (!(kind & 1)) {
                arg0->f206 = 1;
            }
            arg0->f120 = arg2->x + arg2->w + arg1;
        }
    }
    arg0->flags |= 8;
    D_800c76b0.f19A5C |= 0x40;
    return 1;
}

s32 func_80069aa8(Arg069aa8 *arg0, s32 arg1, Arg269aa8 *arg2) {
    extern s32 func_80040bb4(s32);
    extern s32 func_8006b264(Arg269aa8 *, s32);

    s32 r;
    s32 d;
    s32 dx;
    s32 dy;
    s32 dist;
    s32 adiff;

    if (((u32)arg0 << 1) & 1U) {
        arg0->f2C = arg1;
    }
    r = arg2->f06 >> 1;
    d = (arg2->f02 + r) - arg0->f128;
    if (d < 0) {
        d = -d;
    }
    if (r / 2 < d) {
        arg0->f2C += ((d * 2 - r) * 160) / r;
    }
    dx = (arg0->f128 + arg0->f13E) - (arg2->f02 + r);
    dy = arg0->f2C - (func_8006b264(arg2, arg0->f13E) - r);
    dist = func_80040bb4(dx * dx + dy * dy);
    r -= dist;
    adiff = r;
    if (r < 0) {
        adiff = -r;
    }
    if (adiff >= 11) {
        dist++;
        arg1 = dx * r;
        arg0->f128 += arg1 / dist;
        arg1 = dy * r;
        arg0->f2C += arg1 / dist;
    }
    return 1;
}

s32 func_80069c60(s32 arg0, s32 arg1, s32 arg2, Rect_69c60 *arg3) {
    switch ((arg3->flags & 0x30) >> 4) {
    case 0:
        arg2 = -((arg0 - (arg3->x + arg3->w)) * 1800) / arg3->w;
        break;
    case 1:
        arg2 = -((arg3->x - arg0) * 1800) / arg3->w;
        break;
    case 2:
        arg2 = -((arg1 - (arg3->y + arg3->h)) * 1800) / arg3->h;
        break;
    case 3:
        arg2 = -((arg3->y - arg1) * 1800) / arg3->h;
        break;
    }
    if (arg2 > 1800) {
        arg2 = 1800;
    }
    if (arg2 < 0) {
        arg2 = 0;
    }
    return arg2;
}

s32 func_80069dac(Pos3 *arg0, s32 arg1, s32 arg2, Box9dac *arg3) {
    s32 ret;

    switch ((arg3->flags & 0x30) >> 4) {
        case 0:
            ret = (((arg3->x + arg3->w) - arg0->x) / 540) * 450;
            break;
        case 1:
            ret = ((arg0->x - arg3->x) / 540) * 450;
            break;
        case 2:
            ret = (((arg3->z + arg3->d) - arg0->z) / 540) * 450;
            break;
        case 3:
            ret = ((arg0->z - arg3->z) / 540) * 450;
            break;
    }
    if (arg1 - arg2 < ret) {
        ret = arg1 - arg2;
    }
    if (ret < 0) {
        ret = 0;
    }
    return ret;
}

s32 func_80069ebc(void *arg0, s32 arg1, s32 arg2, void *arg3) {
    extern s32 func_80040bb4();

    s32 temp_lo;
    s32 temp_v0;
    u32 temp_s0;

    temp_s0 = (u16) (*(u16 *)((s8 *)(arg3) + (6))) >> 1;
    temp_lo = temp_s0 * temp_s0;
    temp_v0 = ((*(s16 *)((s8 *)(arg3) + (2))) + temp_s0) - (*(s32 *)((s8 *)(arg0) + (8)));
    return (arg1 - temp_s0) + func_80040bb4(temp_lo - (temp_v0 * temp_v0), temp_lo);
}

s16 func_80069f1c(Vec3i *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern GlobalC76B0_u24 D_800c76b0;

    ScaEntry *end;
    s32 area;
    s32 px = arg0->x;
    s32 pz = arg0->z;
    ScaHead *head = D_800c76b0.f1827C->f20;
    ScaEntry *sca = (ScaEntry *)head;

    end = sca + head->count;
    area = func_800667b0(px, pz, head->cx, head->cz);
    px += arg1;
    pz += arg1;
    D_80112708 = head->base_y;
    D_80112714 = head->base_y;
    D_8011270c = 0;
    D_80139e42 = 0;
    D_80112710 = 0;

    if (arg0->y > 0) {
        D_8011270c = 1;
    }

    if (arg3 == 0) {
        Obj69 *obj;
        for (obj = D_800e18f8; obj != D_800c76b0.f20F48; obj++) {
                do { if ((obj->f0 & 1) && arg0 != &obj->pos) {
                    func_80050eb8(obj);
                    if (func_8004f774(arg0, obj, arg1, 0) != 0) {
                        s32 cy;
                        if ((obj->f124 - obj->f13A) < arg0->y) {
                            goto check_bot;
                        }
                        cy = obj->f124 - obj->f13A;
                        goto set_min;
check_bot:
                        if ((obj->f124 + obj->f13A) >= arg0->y) {
                            if (((u32)obj << 1) & 1U) { obj->f124 = 0; }
                            cy = obj->f124 - obj->f13A;
                            do { D_8011270c |= 1;
                            if (cy < D_80112710) {
                                D_80112710 = cy;
                            } } while (0);
                            cy = arg0->y - 1;
set_min:
                            do { if (cy < D_80139e42) {
                                D_80139e42 = cy;
                            } } while (0);
                        }
                    }
                }
                } while (0);
        }
    }

    goto next_sca;
    do {
        s32 d = arg1 * 2;
        if ((sca->floor & area) &&
            (u32)(px - sca->x) < (u32)(sca->w + d) &&
            (u32)(pz - sca->z) < (u32)(sca->h + d)) {
            u16 attr = sca->attr;
            if ((attr & arg2) && (attr & 0xF) != 0xA) {
                s32 m = sca->mask;
                s32 flr = 0;
                s32 ceil_y;

                while (!(m & 1)) {
                    m >>= 1;
                    flr -= 0x708;
                }
                ceil_y = -(((sca->floor >> 6) & 0x1F) * 0x708);
                switch (sca->attr & 0xF) {
                    case 0:
                        if (((u32)arg0 << 1) & 1U) { D_80112708 = m; }
                        goto def_y;
                    case 1:
                        if (!func_80067578(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case 2:
                        if (!func_800679f0(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case 3:
                        if (!func_80067e6c(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case 4:
                        if (!func_800682dc(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case 5:
                        if (!func_80068e4c(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case 6:
                        if (!func_800691c0(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case 7:
                        if (!func_80069338(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case 8:
                        if (!func_8006956c(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case 10:
                        goto next_sca;
                    case 11:
                        ceil_y += func_80069c60(arg0->x, arg0->z, arg1, sca);
                        goto apply_y;
                    case 12:
                        ceil_y += func_80069dac(arg0, flr, ceil_y, sca);
                        goto apply_y;
                    case 13:
                        ceil_y = func_80069ebc(arg0, flr, ceil_y, sca);
                        goto apply_y;
                    default:
def_y:
                        ceil_y -= ((sca->floor >> 11) * 0x64);
apply_y:
                        if (flr >= arg0->y) {
                            if (ceil_y < arg0->y) {
                                D_8011270c |= 1;
                                if (ceil_y < D_80112710) {
                                    D_80112710 = ceil_y;
                                }
                            } else {
                                if (ceil_y < D_80139e42) {
                                    D_80139e42 = ceil_y;
                                }
                                if (arg0->y < ceil_y) {
                                    goto next_sca;
                                }
                            }
                        }
                        if (arg0->y < flr) {
                            D_8011270c |= 2;
                            if (D_80112714 < flr) {
                                D_80112714 = flr;
                            }
                        } else if (D_80112708 < flr) {
                            D_80112708 = flr;
                        }
                        break;
                }
            }
        }
next_sca:
        sca++;
    } while (sca != end);
    return D_80139e42;
}

s32 func_8006a42c(S_arg0 *arg0, S_arg1 *arg1) {
    s32 temp_lo;
    s32 res;

    temp_lo = (arg1->unk6 * (arg0->unk0 - arg1->unk0)) / arg1->unk4;
    res = 0;
    if (temp_lo < (arg0->unk8 - arg1->unk2)) {
        res = 2;
        if (-temp_lo < (arg0->unk8 - (arg1->unk2 + arg1->unk6))) {
            res = 3;
        }
    } else if (-temp_lo > (arg0->unk8 - (arg1->unk2 + arg1->unk6))) {
        res = 1;
    }
    return res;
}

s32 func_8006a4d0(Vec32 *arg0, Box6a4d0 *arg1, s32 arg2, s32 arg3) {
    extern s32 func_8006b220(Box6a4d0 *);
    extern s32 func_8006b264(Box6a4d0 *);

    s32 x, z, y, dy;
    u32 w, h;

    x = arg1->x;
    y = func_8006b220(arg1);
    z = arg1->z;
    w = arg1->w;
    dy = func_8006b264(arg1) - y;
    h = arg1->h;

    if (arg3 != 0) {
        switch (func_8006a7ec(arg2)) {
        case 0:
            return func_8006a6c8(arg0->x, arg0->z, x, z, w, h);
        case 1:
            return -func_8006a6c8(arg0->x, arg0->z, x, z, w, h) & 3;
        case 2:
            return func_8006a6c8(arg0->z, arg0->y, z, y, h, dy);
        case 3:
            return -func_8006a6c8(arg0->z, arg0->y, z, y, h, dy) & 3;
        case 4:
            return func_8006a6c8(arg0->y, arg0->x, y, x, dy, w);
        case 5:
            return -func_8006a6c8(arg0->y, arg0->x, y, x, dy, w) & 3;
        }
    } else {
        switch (func_8006a75c(arg2)) {
        case 0:
            return func_8006a6c8(arg0->x, arg0->z, x, z, w, h);
        case 1:
            return func_8006a6c8(arg0->z, arg0->y, z, y, h, dy);
        case 2:
            return func_8006a6c8(arg0->y, arg0->x, y, x, dy, w);
        }
    }
}
