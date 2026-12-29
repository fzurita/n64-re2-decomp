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
    s32 f0;
    u8 pad4[9];
    u8 fD;
    u8 padE[0x1A];
    s32 f28;
} Obj_ovl26_801670b8;

typedef struct {
    u8 pad[0x1828C];
    Obj_ovl26_801670b8 **f1828C;
} GlobalC76B0;

extern void func_8004d3a0(Obj_ovl26_801670b8 *, Obj_ovl26_801670b8 *);
extern void func_8004da40(Obj_ovl26_801670b8 *, void *);
extern GlobalC76B0 D_800c76b0;
extern Obj_ovl26_801670b8 *D_800e13f0[];

void ovl26_801670b8(Obj_ovl26_801670b8 *arg0) {
    Obj_ovl26_801670b8 **p;

    func_8004da40(arg0, &arg0->f28);
    arg0->fD = 0xFF;
    for (p = D_800e13f0; p != D_800c76b0.f1828C; p++) {
        Obj_ovl26_801670b8 *e = *p;
        if (arg0 != e && (e->f0 & 1)) {
            func_8004d3a0(e, arg0);
        }
    }
}
