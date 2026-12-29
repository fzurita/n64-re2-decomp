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
    u8 pad[0x19A5C];
    s32 f19a5c;
} S59b04;

extern S59b04 D_800c76b0;
extern void (*D_8010dd00[])(void *, s32, s32);

void func_80059b04(void *arg0) {
    D_800c76b0.f19a5c |= 0x40;
    D_8010dd00[*(u8 *)((s8 *)arg0 + 5)](arg0, *(s32 *)((s8 *)arg0 + 0x1A4), *(s32 *)((s8 *)arg0 + 0x218));
}
