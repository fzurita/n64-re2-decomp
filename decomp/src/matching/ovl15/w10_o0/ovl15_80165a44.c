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
    s16 x, y, z;
} SVECTOR;

typedef struct {
    u8 pad00[0x234];
    u8 *f234;
} Work;

extern s8 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);

void ovl15_80165a44(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR vec;
    u8 *p;
    s32 base;
    s32 id;

    p = arg0->f234;
    vec.x = func_80033604() << 1;
    vec.y = -0x190;
    vec.z = 0;
    p += 0xA80;
    {
        s32 r = func_80033604() << 4;
        base = (arg1 << 24) | (arg2 << 16);
        id = base | 0x2000;
        func_80037780(id, r, p, &vec);
    }

    vec.x = (func_80033604() << 1) + 0x12C;
    vec.y = -0x12C;
    vec.z = 0x384;
    func_80037780(id, func_80033604() << 4, p, &vec);

    vec.x = (func_80033604() << 1) - 0x258;
    vec.y = -0xC8;
    vec.z = -0x3E8;
    func_80037780(id, func_80033604() << 4, p, &vec);

    vec.x = (func_80033604() << 1) - 0x190;
    vec.y = -0x190;
    vec.z = 0xC8;
    func_80037780(base | 0x2800, func_80033604() << 4, p, &vec);
}
