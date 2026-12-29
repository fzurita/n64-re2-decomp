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

extern s32 func_80033604();
extern u8 ovl26_D_801672bc[];
void ovl26_801639d0(void *arg0) {
    u8 temp_v1;
    s32 r;

    r = func_80033604();
    temp_v1 = ovl26_D_801672bc[r & 7];
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x2BE))) = (s8)(temp_v1 + 0x3C);
}
