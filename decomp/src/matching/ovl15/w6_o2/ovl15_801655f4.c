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
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 f6;
    s32 f8;
} Entry15;

extern s32 func_80033604();
extern void ovl15_80165e14();
extern Entry15 ovl15_D_80166134[];
extern s32 ovl15_D_80166364;
void ovl15_801655f4(void *arg0) {
    SVECTOR sv;
    Entry15 *p;

    if ((*(u8 *)((s8 *)(arg0) + (0x2CF))) == 0) {
        ovl15_D_80166364 = func_80033604() & 7;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2CF))) = 4U;
    p = &ovl15_D_80166134[ovl15_D_80166364];
    sv.vx = p->x + ((func_80033604() & 0xFF) * 2 - 0x7F);
    sv.vy = p->y + ((func_80033604() & 0xFF) * 2 - 0x7F);
    sv.vz = p->z + ((func_80033604() & 0xFF) * 2 - 0x7F);
    ovl15_80165e14(arg0, 0, 6, 0x2800, p->f6, p->f8, &sv);
}
