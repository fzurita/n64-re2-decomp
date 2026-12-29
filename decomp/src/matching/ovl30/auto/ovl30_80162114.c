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

extern s32 ovl30_80167c1c();
extern s32 ovl30_D_80167de4;
void ovl30_80162114(void *arg0) {
    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    ((s32 (*)()) (&ovl30_D_80167de4)[(*(u8 *)((s8 *)(arg0) + (5)))])();
    (*(u8 *)((s8 *)(temp_s1) + (6))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
    (*(u8 *)((s8 *)(temp_s1) + (7))) = (u8) (*(u8 *)((s8 *)(arg0) + (6)));
    (*(u8 *)((s8 *)(temp_s1) + (8))) = (u8) (*(u8 *)((s8 *)(arg0) + (7)));
    (*(u16 *)((s8 *)(temp_s1) + (0x1E))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E0)));
    (*(u16 *)((s8 *)(temp_s1) + (0x20))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E2)));
    (*(u16 *)((s8 *)(temp_s1) + (0x22))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E4)));
    ovl30_80167c1c(arg0);
}
