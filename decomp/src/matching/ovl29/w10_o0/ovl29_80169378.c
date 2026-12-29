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
    u8 pad00[0xC];
    s16 f0C;
} Inner;

typedef struct {
    u8 pad00[0x120];
    Inner *f120;
} Sub;

typedef struct {
    u8 pad00[0x2BB];
    s8 f2BB;
    u8 pad2BC;
    u8 f2BD;
    u16 f2BE;
} Work;

extern u8 func_80033604(void);
extern void func_80066288(Work *, Sub *);
extern s8 ovl29_D_801697ea;
extern s8 ovl29_D_801697eb;

void ovl29_80169378(Work *arg0, Sub *arg1) {
    switch (arg0->f2BD) {
    case 0:
        arg1->f120->f0C += 0x400;
        if (arg1->f120->f0C > 0xC00) {
            arg1->f120->f0C = 0xC00;
            arg0->f2BD = 1;
            arg0->f2BE = 0;
            arg0->f2BB = 3;
        }
        break;
    case 1:
        arg1->f120->f0C -= 0x1F4;
        arg0->f2BE += 0x64;
        if (--arg0->f2BB == -1) {
            arg0->f2BB = 3;
            arg0->f2BD = 2;
        }
        break;
    case 2:
        arg1->f120->f0C += 0x1F4;
        arg0->f2BE -= 0x64;
        if (--arg0->f2BB == -1) {
            arg0->f2BB = 3;
            arg0->f2BD = 1;
        }
        break;
    }
    ovl29_D_801697eb = 7 - (func_80033604() % 15U);
    ovl29_D_801697ea = 7 - (func_80033604() % 15U);
    func_80066288(arg0, arg1);
}
