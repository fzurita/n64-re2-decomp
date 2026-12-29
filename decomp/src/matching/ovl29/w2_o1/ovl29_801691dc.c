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

extern void (*ovl29_D_801698d4[])(void *);
void ovl29_801691dc(void *arg0) {
    ovl29_D_801698d4[*(u8 *)((s8 *)(arg0) + 0x2BC)](arg0);
}
