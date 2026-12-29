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
    u8 pad0[0x1E0];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    u8 f1E8;
    u8 f1E9;
    u8 pad1EA[0xBE];
    s16 f2A8;
    s16 f2AA;
    s16 f2AC;
} Obj334c8;

typedef struct {
    u32 off : 16;
    u32 cnt : 16;
} Hdr334c8;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
} Frame334c8;

void func_800334c8(Obj334c8 *arg0, u8 *arg1, u8 *arg2, s32 arg3) {
    u32 off0 = arg0->f1E8 * 4;
    Hdr334c8 hdr = *(Hdr334c8 *)(arg2 + off0);
    u8 *base;
    u32 cnt;
    u32 off;
    u32 idx;
    u32 stride;
    u32 mul;
    Frame334c8 *frame;
    u32 x, z;
    u16 y;
    s16 vx, vz;
    s16 old0, old1, old2;

    cnt = hdr.cnt;
    if (arg3 != 0) {
        off = hdr.off;
        idx = cnt - arg0->f1E9 - 1;
        base = arg2 + off;
    } else {
        off = hdr.off;
        idx = arg0->f1E9;
        base = arg2 + off;
    }
    stride = *(u32 *)(arg1 + 4) >> 18;
    {
        u32 off1 = idx * 4;
        mul = stride * (*(u32 *)(base + off1) & 0xFFF);
        frame = (Frame334c8 *)(arg1 + *(u16 *)arg1);
        frame = (Frame334c8 *)((u8 *)frame + mul * 4);
    }
    x = frame->f4;
    z = frame->f8;
    y = frame->fA;
    vx = x;
    vz = z;
    if (arg0->f1E9 == 0) {
        *(s32 *)&arg0->f2A8 = 0;
        arg0->f2AC = 0;
        if (arg3 != 0) {
            u32 off2;
            arg0->f2A8 = x;
            arg0->f2AA = y;
            arg0->f2AC = z;
            off2 = arg0->f1E8 * 4;
            mul = stride * (*(u32 *)(arg2 + ((Hdr334c8 *)(arg2 + off2))->off) & 0xFFF);
            frame = (Frame334c8 *)(arg1 + *(u16 *)arg1);
            frame = (Frame334c8 *)((u8 *)frame + mul * 4);
            arg0->f2A8 += frame->f4;
            arg0->f2AA += frame->fA;
            arg0->f2AC += frame->f8;
        }
    }
    old0 = arg0->f2A8;
    old1 = arg0->f2AA;
    old2 = arg0->f2AC;
    arg0->f2A8 = vx;
    arg0->f2AA = y;
    arg0->f2AC = vz;
    arg0->f1E0 = vx - old0;
    arg0->f1E2 = y - old1;
    arg0->f1E4 = vz - old2;
}
