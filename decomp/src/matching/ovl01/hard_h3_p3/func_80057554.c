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
    u8 pad0[0x4C];
    u8 f4C[0x12C];
} Part57554;

typedef struct {
    u32 f0;
    u8 pad4[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x176];
    u16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    u8 pad1F4[0x40];
    Part57554 *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[9];
    u8 f25D;
} Ent57554;

typedef struct {
    u8 pad0[0x1828C];
    Ent57554 **end;
    u8 pad18290[0x17E6];
    u8 f19A76;
} S_c76b0;

extern s32 func_80032e74(Ent57554 *, s32, s32, s32);
extern u8 func_80033144(Ent57554 *, Ent57554 *);
extern u32 func_80040bb4(s32);
extern s32 func_8006ab40(void *, void *, s32, s32);
extern S_c76b0 D_800c76b0;
extern Ent57554 *D_800e13f0[];

s32 func_80057554(Ent57554 *arg0, u32 arg1, s16 arg2) {
    Ent57554 *best = NULL;

    if (D_800c76b0.f19A76 != 0) {
        u32 min_dist = arg1;
        Ent57554 **pp = D_800e13f0;
        do {
            Ent57554 *ent = *pp;
            if ((ent->f0 & 1) && !(ent->f1AA & 0xE000)) {
                s32 dx = arg0->x - ent->x;
                s32 dz = arg0->z - ent->z;
                u32 dist = func_80040bb4(dx * dx + dz * dz);
                s32 ok = 0;
                if (ent->f1F2 >= 0) {
                    if (func_8006ab40(arg0->f234[arg0->f25D].f4C, ent->f234[ent->f25D].f4C, 0x2080, 1) == 0 &&
                        func_80032e74(arg0, ent->x, ent->z, arg2) == 0) {
                        ok = (func_80033144(arg0, ent) == 0);
                    }
                }
                if (ok != 0 && dist < min_dist) {
                    min_dist = dist;
                    best = ent;
                }
            }
            pp++;
            if (((u32)pp << 1) & 1U) { *pp = ent; }
        } while (pp != D_800c76b0.end);
        if (best != NULL) {
            goto L_found;
        }
    }
    arg0->f250 = arg0;
    return 0;
L_found:
    arg0->f250 = best;
    return 1;
}
