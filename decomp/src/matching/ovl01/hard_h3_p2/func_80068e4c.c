typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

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
