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
    s32 x;
    s32 y;
    s32 z;
} Vec32;

typedef struct {
    u32 f00;
    u8 pad04[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x1AA - 0x34];
    u16 f1AA;
    u8 pad1AC[0x1F2 - 0x1AC];
    s16 f1F2;
} Ent5fb54;

typedef struct {
    u8 pad0[0x18288];
    Ent5fb54 *f18288;
    Ent5fb54 **f1828C;
    u8 pad18290[0x19A76 - 0x18290];
    u8 f19A76;
} GlobalC76B0;

extern s16 func_80032d14(s32, s32, s32, s32);
extern u32 func_80040bb4(s32);
extern s32 func_8006087c(s16, s16, s16, s32 *);
extern GlobalC76B0 D_800c76b0;
extern Ent5fb54 *D_800e13f0[];

Ent5fb54 *func_8005fb54(Vec32 *arg0, s16 arg1, u32 arg2, s16 arg3) {
    s32 dx;
    Ent5fb54 **ep;
    Ent5fb54 *best = NULL;
    u32 best_dist;

    if (D_800c76b0.f19A76 == 0) {
        return D_800c76b0.f18288;
    }
    best_dist = arg2;
    ep = D_800e13f0;
    do {
        Ent5fb54 *e = *ep;
        if (!(e->f00 & 1)) {
            ep++;
            continue;
        }
        if (!(e->f1AA & 0xE000)) {
            s32 dz;
            u32 dist;
            s32 ang;
            dx = arg0->x - e->x;
            dz = arg0->z - e->z;
            dist = func_80040bb4(dx * dx + dz * dz);
            ang = (s16)func_80032d14((s16)arg0->x, (s16)arg0->z, (s16)e->x, (s16)e->z);
            if (e->f1F2 >= 0) {
                if (func_8006087c(ang, arg1, arg3, &dx) == 0 && dist < best_dist) {
                    best_dist = dist;
                    best = e;
                }
            }
        }
        ep++;
    } while (ep != D_800c76b0.f1828C);
    if (best == NULL) {
        return D_800c76b0.f18288;
    }
    return best;
}
