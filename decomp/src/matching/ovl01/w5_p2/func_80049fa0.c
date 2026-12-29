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
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 f10;
    u32 f14;
    u32 f18;
} S49fa0Ent;

typedef struct {
    u32 f00;
    s32 f04;
    S49fa0Ent arr[1];
} S49fa0Hdr;

void func_80049fa0(S49fa0Hdr *arg0) {
    s32 cnt = arg0->f04;
    S49fa0Ent *p = arg0->arr;
    u32 base = (u32)p;

    do {
        p->f00 += base;
        p->f08 += base;
        p->f10 += base;
        p->f18 += base;
        p++;
        cnt--;
    } while (cnt != 0);
}
