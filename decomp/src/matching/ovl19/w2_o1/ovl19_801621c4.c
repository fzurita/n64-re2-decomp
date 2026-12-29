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

typedef struct { u8 pad[5]; u8 unk5; } Work19;
extern s32 ovl19_D_801654c0;
extern s32 ovl19_D_801654e0;
void ovl19_801621c4(Work19 *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(Work19 *)) (&ovl19_D_801654c0)[arg0->unk5])(arg0);
    ((s32 (*)(Work19 *, s32, s32)) (&ovl19_D_801654e0)[arg0->unk5])(arg0, arg1, arg2);
}
