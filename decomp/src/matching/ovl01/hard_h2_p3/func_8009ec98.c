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
    u32 pad0[2];
    u32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2C;
} S_80134318;

typedef struct {
    s32 w[16];
} S_64;

extern S_64 D_801331d0;
extern S_64 D_80133210;
extern S_80134318 D_80134318;
extern S_64 D_80134468;

s32 func_8009ec98(u32 arg0, u32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    u32 lines;
    u32 q;
    u32 rem;

    switch (arg4) {
    case 0: {
        u32 stride;
        u32 line_bytes;
        stride = arg0 * 2;
        lines = 0x800U / stride;
        q = arg1 / lines;
        D_80134318.fC = lines;
        D_80134318.f10 = q;
        rem = arg1 - q * lines;
        D_80134318.f14 = rem;
        D_80134318.f18 = ((arg2 - arg0) << 21) | (stride - 1);
        D_80134318.f20 = 0xF80007C0;
        D_80134318.f24 = 0x003E0001;
        D_80134318.f28 = 0x80000800;
        D_80134318.f2C = 0x00400002;
        line_bytes = lines * 2;
        D_80134318.f8 = arg0 * line_bytes;
        D_80134318.f1C = arg2 * line_bytes;
        D_80134468 = D_801331d0;
        return rem;
    }
    case 1: {
        u32 stride;
        u32 line_bytes;
        stride = arg0 * 4;
        lines = 0x800U / stride;
        q = arg1 / lines;
        D_80134318.fC = lines;
        D_80134318.f10 = q;
        rem = arg1 - q * lines;
        D_80134318.f14 = rem;
        D_80134318.f18 = ((arg2 - arg0) << 22) | (stride - 1);
        D_80134318.f20 = 0xF80007C0;
        D_80134318.f24 = 0x003E0001;
        D_80134318.f28 = 0x80000800;
        D_80134318.f2C = 0x00400002;
        line_bytes = lines * 4;
        D_80134318.f8 = arg0 * line_bytes;
        D_80134318.f1C = arg2 * line_bytes;
        D_80134468 = D_80133210;
        return rem;
    }
    default:
        return 1;
    }
}
