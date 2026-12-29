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
    s16 f0;
    s16 f2;
} Sub390;

typedef struct {
    u8 pad[0x390];
    Sub390 *f390;
} S_8010b328;

extern void func_80007450(void *, s32, s32);
extern void func_8000dcb0(s32);
extern S_8010b328 D_8010b328;
extern s32 D_80139b30;

void func_8004cd88(s16 arg0) {
    D_8010b328.f390->f2 = arg0;
    D_8010b328.f390->f0 = 1;
    func_80007450(&D_80139b30, 0, 0);
    func_8000dcb0(0);
}
