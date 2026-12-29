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
typedef struct { u8 pad[5]; u8 f5; } Obj;
extern void (*ovl28_D_80168fd8[])(Obj *, s32, s32);
static __inline__ void barrier_cse(Obj *arg0, s32 f1, s32 live) {
    s32 a = 0;
    s32 b = 0;
    if (f1 != 0 && live != 0) a = 1;
    if (a != 0 && live != 0) b = 1;
    if (b != 0 && live != 0) arg0->f5 = 1;
}
void ovl28_801626d8(Obj *arg0, s32 arg1, s32 arg2) {
    ((void (*)(Obj *))ovl28_D_80168fd8[arg0->f5])(arg0);
    barrier_cse(arg0, 0, (s32)arg0);
    ovl28_D_80168fd8[arg0->f5](arg0, arg1, arg2);
}