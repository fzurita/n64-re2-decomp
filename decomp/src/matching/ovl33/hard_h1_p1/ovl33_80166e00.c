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
    u8 pad0[0x2B4];
    u8 f2B4;
    u8 pad1[9];
    u8 f2BE;
    u8 f2BF;
} Work33;

typedef struct {
    u8 pad0[0x19D40];
    Work33 *unk19D40;
} S_800c76b0;

extern void func_80052c6c(s32, s32, s32, Work33 *);
extern void func_80052d10(s32, s32, s32, s32);
extern S_800c76b0 D_800c76b0;
void ovl33_80166e00(Work33 *arg0) {
    Work33 *p;
    u32 tmp;
    u32 f;

    D_800c76b0.unk19D40->f2BF &= ~(2 << arg0->f2B4);
    tmp = arg0->f2BE;
    if (tmp != 0) {
        arg0->f2BE = tmp - 1;
        p = D_800c76b0.unk19D40;
        tmp = arg0->f2B4;
        f = p->f2BF;
        f |= (2 << tmp);
        p->f2BF = f;
        func_80052c6c(3, 0x82, 0, p);
        func_80052d10(0x19, 0x82, 0, 3);
    } else if ((((u32)arg0 << 1) & 1U) != 0) {
        f = arg0->f2B4;
        arg0->f2BF = f;
    }
}
