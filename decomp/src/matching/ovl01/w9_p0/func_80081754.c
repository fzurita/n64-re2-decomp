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
    s16 a[3];
} S6;

typedef struct {
    u8 unk0;
    u8 unk1;
} S_11b570;

typedef struct {
    u8 pad0[5];
    s8 f05;
    u8 f06;
    u8 pad07;
    u8 f08;
    u8 pad09[0x1A3];
    u16 f1AC;
    u8 pad1AE[0x32];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x30];
    s32 f21C;
    s32 f220;
    u8 pad224[0x43];
    u8 f267;
    u16 f268;
} Obj81754;

extern s32 func_80069854(Obj81754 *, s32, s32);
extern u8 func_80081d1c(Obj81754 *, s32, s32);
extern u8 func_80081de8(Obj81754 *, s32, s32);
extern void func_80083758(void *, u8);
extern const S6 D_800b9cf0;
extern u8 D_800e8d00[];
extern s32 D_80112718;
extern S_11b570 D_8011b570[];

void func_80081754(Obj81754 *arg0) {
    S6 s = D_800b9cf0;
    s32 st = arg0->f06;

    switch (st) {
    case 0:
        if (arg0->f08 < 0x10U) {
            arg0->f1E0 = D_8011b570[arg0->f08 + 0x10].unk0;
        } else {
            arg0->f1E0 = D_8011b570[arg0->f08 - 0x40].unk0;
        }
        arg0->f1E4 = 0;
        arg0->f1E8 = (s.a[0] << 24) + 0x700;
        arg0->f06 = 1;
    case 1:
        if (func_80081d1c(arg0, arg0->f21C, arg0->f220)) {
            arg0->f06 = 2;
        }
        break;
    case 2:
        if ((!(arg0->f1AC & 0x10) || func_80069854(arg0, 0x1C2, D_80112718) == 0) &&
            func_80081de8(arg0, arg0->f21C, arg0->f220)) {
            func_80083758(D_800e8d00, arg0->f267);
            arg0->f05 = 6;
            arg0->f06 = 0;
            if (arg0->f268 & 4) {
                arg0->f05 = 0x12;
                arg0->f06 = st;
            }
        }
        break;
    }
}
