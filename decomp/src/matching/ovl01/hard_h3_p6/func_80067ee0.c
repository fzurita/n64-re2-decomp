typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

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

extern s32 func_80066ec8(Actor67EE0 *, s32, Rect67EE0 *);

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
