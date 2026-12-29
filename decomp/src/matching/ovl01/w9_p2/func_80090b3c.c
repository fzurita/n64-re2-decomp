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

extern void func_8004786c(void *, s32, s32, s32);
extern void func_800478ac(void *, s32, s32);
extern void func_800478b8(void *, u16, u16);
extern void func_800479bc(void *, s32, s32);
extern void func_800479c8(void *, void *, s32, s32);
extern void func_80047b04(void *, s32);

typedef struct {
    u8 f0, f1, f2, f3;
    u16 f4, f6;
} Entry8;

typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 pad4[6];
    s16 fA;
    void *fC;
    s32 f10;
} Sprt20;

extern u8 *D_800c52dc;
extern Entry8 D_8012f9a0[14];
extern s32 D_8012fa54;

void func_80090b3c(void) {
    u8 *b;
    u8 *a;
    Sprt20 *p;
    s32 i, j;

    func_800479c8((void *)(((u32)D_800c52dc + 0x4D007) & ~7), &D_8012fa54, 0x15C3, 1);
    b = D_800c52dc + 0x3C004;
    a = D_800c52dc + 0x3BB64;
    if (a < b) {
        a = b;
    }
    p = (Sprt20 *)(a + 0xA64);
    i = 14;
    do {
        i--;
        j = 2;
        do {
            func_80047b04(p, 0);
            func_8004786c(p, 0x80, 0x80, 0x80);
            if (D_8012f9a0[i].f3 != 0) {
                func_800478ac(p, (D_8012f9a0[i].f2 & 3) * 8, 0);
            } else {
                func_800478ac(p, ((D_8012f9a0[i].f2 & 3) * 8) | 0x20, 0);
            }
            j--;
            func_800478b8(p, D_8012f9a0[i].f4, D_8012f9a0[i].f6);
            func_800479bc(p, 8, 8);
            p->fC = &D_8012fa54;
            p->fA = 0;
            p->f3 = 0;
            p++;
        } while (j != 0);
    } while (i != 0);
}
