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
    u8 pad[0x18264];
    s32 f18264;
} GlobalC76B0;

typedef struct {
    u8 pad0[0x26E];
    u8 f26E;
    u8 pad26F[0x4D];
    void (*f2BC)(void *);
    u8 pad2C0[4];
    u8 f2C4;
} Obj_ovl22_801626f0;

extern void ovl22_80162568(void *, s32, s32, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;
extern s32 ovl22_D_80166900;
extern u8 ovl22_D_80166903;
extern s32 ovl22_D_80166904;

void ovl22_801626f0(Obj_ovl22_801626f0 *arg0) {
    switch (arg0->f2C4) {
    case 0:
        ovl22_D_80166900 = arg0->f26E;
        ovl22_80162568(arg0, 1, 0, 6, 0x1000, 3);
        arg0->f2BC = (void (*)(void *))ovl22_801626f0;
        arg0->f2C4++;
        return;
    case 4:
    case 7:
    case 10:
        ovl22_D_80166904 = arg0->f26E;
        arg0->f26E = ovl22_D_80166903;
        if (D_800c76b0.f18264 & 0x40) {
            ovl22_80162568(arg0, 1, 0, 6, 0x1000, 3);
        }
        arg0->f26E = ((u8 *)&ovl22_D_80166904)[3];
        if (arg0->f2C4 == 10) {
            arg0->f2BC = NULL;
        }
    default:
        arg0->f2C4++;
        return;
    }
}
