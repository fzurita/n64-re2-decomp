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

extern s32 ovl17_801678c8();
extern s32 ovl17_80167b1c();
extern void (*ovl17_D_80167db0[])(void *, s32, s32);

void ovl17_80162148(void *arg0, s32 arg1, s32 arg2) {
    u8 *p = (u8 *)arg0 + 0x2B4;

    ovl17_801678c8();
    ovl17_D_80167db0[*(u8 *)((u8 *)arg0 + 0x2BE)](arg0, arg1, arg2);
    ovl17_80167b1c(arg0);
    if (*(s16 *)((u8 *)arg0 + 0x2B4) != 0) {
        *(s16 *)((u8 *)arg0 + 0x2B4) -= 1;
    }
    if (p[0x1A] != 0) {
        p[0x1A] -= 1;
    }
    if (*(s16 *)(p + 4) != 0) {
        *(u16 *)(p + 6) += 1;
    } else {
        *(u16 *)(p + 6) = 0;
        p[0x1B] = *(u8 *)((u8 *)arg0 + 5);
        p[0x1C] = *(u8 *)((u8 *)arg0 + 6);
        p[0x1D] = *(u8 *)((u8 *)arg0 + 7);
    }
}
