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
    s32 f0;
    volatile s32 *f4;
} S_adc;

typedef struct {
    s32 f0;
    volatile s32 *f4;
    void *f8;
} S_ae4;

extern s32 func_8000cb60();
extern void func_800879a0();
extern s32 D_80131f10;
extern volatile s32 ovl04_D_80180ad8;
extern S_adc ovl04_D_80180adc;
extern S_ae4 ovl04_D_80180ae4;
extern s32 ovl04_D_80181f94;

s32 ovl04_8017ff88(s32 arg0) {
    s32 temp_a0;

    ovl04_D_80180adc.f0 = 5;
    temp_a0 = arg0 >> 4;
    ovl04_D_80180adc.f4 = &ovl04_D_80180ae4;
    ovl04_D_80180ae4.f0 = temp_a0;
    ovl04_D_80180ae4.f4 = &ovl04_D_80180ad8;
    ovl04_D_80180ae4.f8 = &ovl04_D_80181f94;
    if (temp_a0 == 0) {
        ovl04_D_80180ad8 = 0;
        func_8000cb60(&ovl04_D_80181f94, 0, 0);
    } else if (D_80131f10 != 0) {
        func_800879a0(&ovl04_D_80180adc);
        return 1;
    } else {
        ovl04_D_80180ad8 = 0xA;
        func_8000cb60(&ovl04_D_80181f94, 0, 0);
    }
    return 1;
}
