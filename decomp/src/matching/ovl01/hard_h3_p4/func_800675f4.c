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
    u8 pad0[0x120];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x88];
    u16 f1B4;
    u16 f1B6;
} Actor67;

typedef struct {
    u16 x;
    u16 z;
    u16 w;
    u16 d;
} ColBox67;

extern s32 func_80066ec8(Actor67 *, s32, ColBox67 *);

s32 func_800675f4(Actor67 *arg0, s32 arg1, ColBox67 *arg2) {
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
    if (((u32)num_z << 1) & 1U) return func_80066ec8((Actor67 *)x0, num_z, NULL);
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
