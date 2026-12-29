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

typedef struct S31298A S31298A;
typedef struct {
    u8 pad0[0x1C];
    s32 *(*f1c)(S31298A *, s32, s32, s32);
} S31298Mem;

struct S31298A {
    u8 pad0[4];
    S31298Mem *f04;
    u8 pad1[0x5C - 8];
    s32 f5c;
    s32 f60;
};

typedef struct {
    u8 pad0[0xC];
    s32 f0c;
    u8 pad1[0x1C - 0x10];
    s32 f1c;
} S31298B;

extern void func_8009ef50(s32, s32, s32, s32, s32, s32, s32);
extern s32 D_800ea280;
extern s32 D_801137d8;
extern s32 D_801137dc;

void func_80031298(S31298A *arg0, S31298B *arg1) {
    s32 f0c = arg1->f0c;
    s32 f5c = arg0->f5c;
    s32 f60 = arg0->f60;
    s32 *p = arg0->f04->f1c(arg0, arg1->f1c, 0, 0);

    if (D_800ea280 != 0) {
        func_8009ef50(*p, f0c, f5c, f60, D_801137d8, D_801137dc, D_801137d8);
    }
}
