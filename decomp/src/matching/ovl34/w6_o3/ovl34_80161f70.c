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
extern s32 ovl34_D_80162628;
extern s32 ovl34_D_80162628_b;
void ovl34_80161f70(Work *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(Work *)) (&ovl34_D_80162628)[arg0->unk5])(arg0);
    ((s32 (*)(Work *, s32, s32)) (&ovl34_D_80162628_b)[arg0->unk5])(arg0, arg1, arg2);
}
