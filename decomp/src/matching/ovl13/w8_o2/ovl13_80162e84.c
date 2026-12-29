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
    u8 pad00[0x2C];
    s32 f2C;
    u8 pad30[0x1C4];
    s16 f1F4;
    u8 pad1F6[0xC7];
    s8 f2BD;
} Work;

typedef struct {
    u8 pad00[0x19C72];
    s16 f19C72;
    u8 pad19C74[0x6A];
    s16 f19CDE;
} GState;

extern void ovl13_80165c68(Work *, s32);
extern void ovl13_80165c74(Work *);
extern void ovl13_80165da8(Work *);
extern void ovl13_80165f80(Work *);
extern void ovl13_80165ff0(Work *);
extern GState D_800c76b0;

void ovl13_80162e84(Work *arg0) {
    if (arg0->f2C < D_800c76b0.f19CDE - 0x12C0) {
        ovl13_80165c68(arg0, 4);
    }
    if (--arg0->f1F4 == -1) {
        ovl13_80165c68(arg0, 4);
    }
    ovl13_80165c74(arg0);
    if (D_800c76b0.f19C72 < 0 && arg0->f2BD <= 0) {
        ovl13_80165ff0(arg0);
        return;
    }
    ovl13_80165da8(arg0);
    ovl13_80165f80(arg0);
}
