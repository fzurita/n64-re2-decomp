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

typedef struct S9c1e0 {
    struct S9c1e0 *next;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 pad[2];
    s32 f0c;
    u8 pad2[4];
    u8 f14[0x60];
} S9c1e0;

extern void func_80006650(void *, s32);
extern void func_80006d30(void *, void *, s32);
extern s32 func_8000cd40(s32);
extern S9c1e0 *D_8001290c;
extern s32 D_80132140;
extern s32 D_80132158;

void func_8009c1e0(S9c1e0 *arg0) {
    s32 mask;

    if (arg0->f0c != (s32)0xA8000000) {
        func_80006d30(&D_80132140, &D_80132158, 1);
        arg0->f04 = 3;
        arg0->f05 = 5;
        arg0->f08 = 0xC;
        arg0->f06 = 0xD;
        arg0->f07 = 2;
        arg0->f0c = (s32)0xA8000000;
        arg0->f09 = 1;
        func_80006650(arg0->f14, 0x60);
        mask = func_8000cd40(1);
        arg0->next = D_8001290c;
        D_8001290c = arg0;
        func_8000cd40(mask);
    }
}
