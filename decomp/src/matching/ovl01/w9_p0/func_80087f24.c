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
    u8 pad[0x68];
} PfsEntry;

typedef struct {
    s32 f00;
    u32 *f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    u16 f1C;
    u8 f1E[4];
    u8 f22[0x12];
    s32 f34;
    s32 f38;
} Arg87f24;

extern u32 func_80009640(PfsEntry *, u16, s32, void *, void *, s32, void *);
extern u32 func_8000b7c0(PfsEntry *, s32, u8, s32, s32, s32);
extern u32 func_8000bbf0(PfsEntry *, u16, s32, void *, void *, void *);
extern void func_8000cb60(s32, s32, s32);
extern PfsEntry D_80129e94[];

void func_80087f24(Arg87f24 *arg0) {
    *arg0->f04 = func_8000bbf0(&D_80129e94[arg0->f00], arg0->f1C, arg0->f18, arg0->f22, arg0->f1E, &arg0->f10);
    switch (*arg0->f04) {
    case 1:
    case 2:
    case 3:
    case 4:
        func_8000cb60(arg0->f38, 0, 0);
        return;
    case 5:
        if (arg0->f0C == 0) {
            func_8000cb60(arg0->f38, 0, 0);
            return;
        }
        *arg0->f04 = func_80009640(&D_80129e94[arg0->f00], arg0->f1C, arg0->f18, arg0->f22, arg0->f1E, arg0->f14, &arg0->f10);
        switch (*arg0->f04) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
            func_8000cb60(arg0->f38, 0, 0);
            return;
        }
        break;
    }
    *arg0->f04 = func_8000b7c0(&D_80129e94[arg0->f00], arg0->f10, *((u8 *)arg0 + 0xF), arg0->f08, arg0->f14, arg0->f34);
    func_8000cb60(arg0->f38, 0, 0);
}
