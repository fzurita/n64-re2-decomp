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

typedef struct { u8 pad[5]; u8 unk5; } Work;
extern s32 ovl25_D_80163098;
extern s32 ovl25_D_801630b8;
void ovl25_80162138(Work *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(Work *)) (&ovl25_D_80163098)[arg0->unk5])(arg0);
    ((s32 (*)(Work *, s32, s32)) (&ovl25_D_801630b8)[arg0->unk5])(arg0, arg1, arg2);
}
