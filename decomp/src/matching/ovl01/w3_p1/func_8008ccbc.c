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
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} S8ccbc;

void func_8008ccbc(void) {
    S8ccbc s;
    s.a = 0x1C0;
    s.b = 0x100;
    s.c = 0x40;
    s.d = 0x100;
}
