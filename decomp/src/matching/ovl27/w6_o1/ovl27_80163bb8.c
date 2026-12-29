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
    u8 f0;
    u8 f1;
    u16 pad2;
    u16 f4;
} Entry6;

typedef struct {
    u8 pad[0x38];
    u8 f38;
    u8 pad2[0x13F];
} Elem178;

typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    Elem178 *f234;
} Obj_ovl27_80163bb8;

extern void func_80037780(s32, s32, void *, SVECTOR *);
extern Entry6 ovl27_D_80163e1c[];

void ovl27_80163bb8(Obj_ovl27_80163bb8 *arg0, u8 arg1, u8 arg2) {
    SVECTOR vec;
    Entry6 *e = &ovl27_D_80163e1c[arg2];
    s32 rot = arg0->f66;
    void *ptr = &arg0->f234[arg1].f38;

    vec.x = 0;
    vec.y = 0;
    vec.z = 0;
    func_80037780((e->f0 << 24) | (e->f1 << 16) | e->f4, rot, ptr, &vec);
}
