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
    s32 f00;
    void *f04;
} Req;

typedef struct {
    s32 f00;
    volatile s32 *f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s16 f1C;
    u8 f1E[4];
    u8 f22[0x10];
    u8 pad32[2];
    void *f34;
    void *f38;
} Param;

typedef struct {
    u8 data[0x824];
} Slot;

extern void func_8000c9e0(void *, s32, s32);
extern void func_8000cb60(void *, s32, s32);
extern void func_8000de9c(void *, void *, s32);
extern void func_80082224(void *, void *, s32);
extern void func_800879a0(Req *);

extern u8 *ovl04_D_80180770;
extern volatile s32 ovl04_D_80180ad8;
extern Req ovl04_D_80180adc;
extern Param ovl04_D_80180d3c;
extern s32 ovl04_D_80181f94;
extern Slot ovl04_D_80181fec[];

s32 ovl04_8017facc(void *arg0, u8 *arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5) {
    ovl04_D_80180adc.f00 = 7;
    ovl04_D_80180adc.f04 = &ovl04_D_80180d3c;
    ovl04_D_80180d3c.f00 = *ovl04_D_80180770;
    ovl04_D_80180d3c.f1C = arg2;
    ovl04_D_80180d3c.f04 = &ovl04_D_80180ad8;
    ovl04_D_80180d3c.f14 = arg4;
    ovl04_D_80180d3c.f18 = arg3;
    func_80082224(ovl04_D_80180d3c.f22, arg1, 0x10);
    func_80082224(ovl04_D_80180d3c.f1E, arg1 + 0x10, 4);
    ovl04_D_80180d3c.f0C = 0;
    ovl04_D_80180d3c.f08 = arg5;
    ovl04_D_80180d3c.f34 = arg0;
    ovl04_D_80180d3c.f38 = &ovl04_D_80181f94;
    if (*ovl04_D_80180770 == 0) {
        s32 idx = (arg1[0x12] - 0x1A) * 10 + (arg1[0x13] - 0x1A);
        u8 *base_p = ovl04_D_80181fec;
        func_8000de9c(arg0, (void *)((idx * 0x824 + arg5) + (s32)base_p), ovl04_D_80180d3c.f14);
        func_8000cb60(ovl04_D_80180d3c.f38, 0, 0);
        ovl04_D_80180ad8 = 0;
        return ovl04_D_80180ad8;
    }
    func_800879a0(&ovl04_D_80180adc);
    func_8000c9e0(&ovl04_D_80181f94, 0, 1);
    return ovl04_D_80180ad8;
}
