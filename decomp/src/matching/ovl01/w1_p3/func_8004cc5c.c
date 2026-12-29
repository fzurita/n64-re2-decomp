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
    u8 a;
    u8 pad[3];
    void (*fn)(void);
} S_8004cc5c;

extern s32 func_80001180(u8);
extern void func_8004cbf4(s32);
extern S_8004cc5c D_8010b2e0[];

void func_8004cc5c(s32 arg0) {
    func_8004cbf4(func_80001180(D_8010b2e0[arg0].a));
    D_8010b2e0[arg0].fn();
}
