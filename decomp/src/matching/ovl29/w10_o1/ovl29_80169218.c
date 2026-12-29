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
    u8 pad0[0xC];
    s16 fC;
} Sub120;

typedef struct {
    u8 pad0[0x120];
    Sub120 *f120;
} Work1;

typedef struct {
    u8 pad0[0x2BC];
    s8 f2BC;
    u8 f2BD;
    u16 f2BE;
} Work0;

extern u32 func_80033604(void);
extern void func_80066288(void *, void *);
extern s8 ovl29_D_801697ea;
extern s8 ovl29_D_801697eb;

void ovl29_80169218(Work0 *arg0, Work1 *arg1) {
    switch (arg0->f2BD) {
    case 0:
        arg1->f120->fC += 0x400;
        if (arg1->f120->fC > 0x1000) {
            arg1->f120->fC = 0x1000;
            arg0->f2BD = 1;
            arg0->f2BE = 0;
            ovl29_D_801697eb = 7 - (func_80033604() & 0xFF) % 14U;
            ovl29_D_801697ea = 7 - (func_80033604() & 0xFF) % 14U;
        }
        break;
    case 1:
        arg1->f120->fC -= arg0->f2BE;
        arg0->f2BE += 100;
        if (arg1->f120->fC < 0) {
            arg1->f120->fC = 0;
            arg0->f2BC = 0;
            arg0->f2BD = 0;
            ovl29_D_801697eb = 0;
            ovl29_D_801697ea = 0;
        }
        break;
    }
    func_80066288(arg0, arg1);
}
