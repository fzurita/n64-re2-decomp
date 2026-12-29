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
    u8 pad00[0x66];
    s16 rot_y;
    u8 pad68[0x206];
    u8 f26E;
} Work;

typedef struct {
    u8 pad00[6];
    s16 f06;
    s32 f08;
} Entry12;

extern u8 func_80033144(Work *, void *);
extern s32 func_80033604(void);
extern void ovl23_801628f0(Work *, s32, s32, s32, s32, s32, Entry12 *);
extern void ovl23_801629c4(Work *, s32, s32, s32, s32, s32, Entry12 *);
extern s32 D_800e1130;
extern Entry12 ovl23_D_80166130[];

void ovl23_80162a18(Work *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 base;
    u32 n;
    Entry12 *e;

    base = 0;
    n = 36;
    if (arg5 & 2) {
        if (func_80033144(arg0, &D_800e1130)) {
            base = 18;
        }
        n = 18;
    }
    if (arg5 & 1) {
        n = 6;
        base += (u8)(arg0->f26E % 3) * 6;
    }
    while (arg1--) {
        e = &ovl23_D_80166130[base + (u32)(func_80033604() & 0xFF) % n];
        if (arg5 & 4) {
            ovl23_801629c4(arg0, arg2, arg3, arg4, arg0->rot_y + e->f06, e->f08, e);
        } else {
            ovl23_801628f0(arg0, arg2, arg3, arg4, arg0->rot_y + e->f06, e->f08, e);
        }
    }
}
