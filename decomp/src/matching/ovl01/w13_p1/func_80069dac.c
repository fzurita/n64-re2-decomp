typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;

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
    u16 f8;
    u16 flags;
} Box9dac;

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
