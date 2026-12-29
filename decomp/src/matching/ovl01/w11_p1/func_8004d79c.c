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
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 padC[0xA];
    u16 f16;
    u8 pad18[2];
    u16 f1A;
    u8 pad1C[4];
} Box4d79c;

typedef struct {
    u32 flags;
    u8 pad4[0x11C];
    Box4d79c boxes[11];
    u8 pad280[4];
    s32 count;
} Ent4d79c;

typedef struct {
    u8 pad0[0x1828C];
    Ent4d79c **end;
    u8 pad18290[0x1AA8];
    Ent4d79c *list[1];
} S_c76b0;

extern s32 func_80040bb4(s32);
extern S_c76b0 D_800c76b0;
extern s32 D_80139ba0;

s32 func_8004d79c(Vec3s *arg0, s32 arg1, s32 arg2) {
    S_c76b0 *g = &D_800c76b0;
    Ent4d79c **pp = g->list;

    while (pp != g->end) {
        Ent4d79c *ent = *pp;
        if (ent->flags & 1) {
            if (!(ent->flags & 2)) {
                Box4d79c *box = ent->boxes;
                D_80139ba0 = ent->count;
loop_box:
                if (--D_80139ba0 >= 0) {
                    s32 r = arg1 + box->f16;
                    s32 dx = box->x - arg0->x;
                    if ((u32)(dx + r) <= (u32)(r * 2)) {
                        s32 dz = box->z - arg0->z;
                        if ((u32)(dz + r) <= (u32)(r * 2)) {
                            r -= func_80040bb4(dx * dx + dz * dz);
                            if (r > 0) {
                                s32 h = box->f1A + arg2;
                                s32 dy = box->y - arg0->y;
                                if (dy > -h && dy < h) {
                                    return 1;
                                }
                            }
                        }
                    }
                    box++;
                    goto loop_box;
                }
            }
        }
        pp++;
    }
    return 0;
}
