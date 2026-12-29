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
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad0[0x24];
    u8 *f24;
} Sub27c;

typedef struct {
    u8 pad0[0x1827C];
    Sub27c *f1827C;
    u8 pad18280[0x17C1];
    u8 f19A41;
    u8 pad19A42[0x1A];
    u32 f19A5C;
    u8 pad19A60[0x7B9C];
    s16 f215FC;
} S_c76b0;

typedef struct {
    u8 pad0[0x28];
    u8 f28[0x20C];
    void *f234;
    u8 pad238[8];
    void *f240;
} Obj35e3c;

extern void func_80036290(Obj35e3c *, void *, void *);
extern void func_80036734(Obj35e3c *, void *);
extern void func_8004a0a8(Obj35e3c *);
extern u8 func_8004a328(void *, u32, void *);
extern S_c76b0 D_800c76b0;
extern MATRIX D_800e9134;
extern MATRIX D_800e9154;
extern s32 D_800eb8e8;

void func_80035e3c(Obj35e3c *arg0) {
    void *p = arg0->f234;

    func_80036290(arg0, p, &D_800eb8e8);
    func_80036734(arg0, p);
    if ((D_800c76b0.f19A5C & 0x10000) &&
        (D_800c76b0.f19A41 == 2 || func_8004a328(D_800c76b0.f1827C->f24 + (D_800c76b0.f215FC << 5), D_800c76b0.f19A41, arg0->f28))) {
        MATRIX saved;
        void *old_p;

        func_8004a0a8(arg0);
        old_p = arg0->f234;
        arg0->f234 = arg0->f240;
        func_80036290(arg0, p, &D_800eb8e8);
        saved = D_800e9134;
        D_800e9134 = D_800e9154;
        func_80036734(arg0, arg0->f234);
        D_800e9134 = saved;
        arg0->f234 = old_p;
    }
}
