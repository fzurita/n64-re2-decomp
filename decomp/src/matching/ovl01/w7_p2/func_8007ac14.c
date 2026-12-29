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
    u8 pad[0x21962];
    u8 f21962;
} S7ac14Glob;

typedef struct {
    u8 pad[0x234];
    u8 *f234;
} S7ac14Obj;

extern S7ac14Glob D_800c76b0;
extern void func_8008794c(S7ac14Obj *, void *, s32);

void func_8007ac14(S7ac14Obj *arg0) {
    if (D_800c76b0.f21962 & 0xC) {
        func_8008794c(arg0, arg0->f234, 1);
        func_8008794c(arg0, arg0->f234 + 0xBC0, 1);
        func_8008794c(arg0, arg0->f234 + 0xD38, 1);
        func_8008794c(arg0, arg0->f234 + 0xEB0, 1);
        func_8008794c(arg0, arg0->f234 + 0x11A0, 1);
        func_8008794c(arg0, arg0->f234 + 0x1318, 1);
    }
}
