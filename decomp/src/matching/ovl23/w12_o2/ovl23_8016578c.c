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
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad00[0x38];
    u8 f38;
} Parts;

typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x5F];
    s16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x3C];
    Parts *f234;
} Work;

extern void func_8003331c(Work *, s32, s32, s32);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80089d54(Work *, s32, s32, s32);

void ovl23_8016578c(Work *arg0, s32 arg1, s32 arg2) {
    Parts *parts = arg0->f234;
    SVECTOR sv;

    sv.vy = -300;
    sv.vz = 0;
    switch (arg0->f06) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        sv.vx = 250;
        func_80037780(0x62300, 0, &parts->f38, &sv);
        func_80037780(0x62300, 0, &parts->f38, &sv);
        sv.vx = 250;
        func_80037780(0x62300, 0x800, &parts->f38, &sv);
        func_80037780(0x62300, 0x800, &parts->f38, &sv);
        arg0->f06++;
    case 1:
        arg0->f1E8 = 0;
        func_80089d54(arg0, arg1, arg2, 0x1000);
        arg0->f66 += 0x800;
        func_8003331c(arg0, arg1, arg2, 0);
        arg0->f66 -= 0x800;
        arg0->f06++;
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x1000);
        if (((u8 *)&arg0->f1E8)[1] == 0x6C) {
            arg0->f06++;
        }
        if (++arg0->f1F6 == 2) {
            if (arg0->f1F4 != 0) {
                sv.vx = 250;
            } else {
                sv.vx = -250;
            }
            arg0->f1F6 = 0;
            arg0->f1F4 ^= 1;
        }
        if (((u8 *)&arg0->f1E8)[1] < 0x50) {
            func_80037780(0x32000, 0, &parts->f38, &sv);
            func_80037780(0x62000, 0, &parts->f38, &sv);
        }
        arg0->f66 += 0x800;
        func_8003331c(arg0, arg1, arg2, 0);
        arg0->f66 -= 0x800;
        break;
    }
}
