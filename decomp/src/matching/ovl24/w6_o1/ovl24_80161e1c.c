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
    u8 pad0[0x234];
    u8 *f234;
} Obj_ovl24_80161e1c;

extern void func_80037780(s32, s32, void *, SVECTOR *);

void ovl24_80161e1c(Obj_ovl24_80161e1c *arg0) {
    SVECTOR vec;
    u8 *base = arg0->f234;

    vec.x = 0;
    vec.y = 0;
    vec.z = 0;
    func_80037780(0x05011600, 0, base + 0x38, &vec);
    vec.y = 500;
    vec.x = 0;
    vec.z = 0;
    vec.x = 0;
    vec.y = 200;
    vec.z = 0;
    func_80037780(0x05011600, 0, base + 0x1B0, &vec);
    vec.x = 0;
    vec.y = 0;
    vec.z = -100;
    func_80037780(0x05011200, 0, base + 0x328, &vec);
}
