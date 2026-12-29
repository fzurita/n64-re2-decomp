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
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

typedef struct {
    u8 pad0[0x120];
    s32 x;
    s32 y;
    s32 z;
    u16 rx;
    u16 rz;
    u8 pad130[0xA];
    u16 ry;
} BoxObj;

s32 func_8004f774(Vec3i *arg0, BoxObj *arg1, s32 arg2, s32 arg3) {
    s32 dx = arg0->x - arg1->x;
    s32 dz = arg0->z - arg1->z;
    s32 rx = arg1->rx + arg2;
    s32 rz = arg1->rz + arg2;

    if ((u32)(dx + rx) > (u32)(rx * 2)) {
        return 0;
    }
    if ((u32)(dz + rz) > (u32)(rz * 2)) {
        return 0;
    }
    if (arg3 != 0) {
        s32 dy = arg0->y - arg1->y;
        s32 ry = arg1->ry - 1;
        if (ry < 0) {
            return 0;
        }
        if ((u32)(dy + ry) > (u32)(ry * 2 + 1)) {
            return 0;
        }
    }
    return 1;
}
