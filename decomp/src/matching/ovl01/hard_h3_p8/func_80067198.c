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
    s16 f1B4;
    s16 f1B6;
} Actor67;

typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} Rect67;

extern s32 func_80066ec8(Actor67 *arg0, s32 arg1, Rect67 *arg2);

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
