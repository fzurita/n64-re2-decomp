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
    s16 x, y, z, pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x2A];
    u16 f2A;
    u8 pad2C[2];
    u16 f2E;
    u8 pad30[2];
    u16 f32;
} Obj_ovl13_801661d8;

extern s32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern s32 D_800e9028;

void ovl13_801661d8(Obj_ovl13_801661d8 *arg0, s32 arg1) {
    SVECTOR vec;
    s32 n = arg1 - 1;

    if (arg1 != 0) {
        do {
            n--;
            vec.x = arg0->f2A + ((s8)func_80033604() << 2);
            vec.y = arg0->f2E + ((s8)func_80033604() << 2);
            vec.z = arg0->f32 + ((s8)func_80033604() << 2);
            func_80037780(0x0C000800, (func_80033604() & 0xFF) * 0x10, &D_800e9028, &vec);
        } while (n != -1);
    }
}
