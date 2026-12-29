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
    s32 f0;
    u8 pad4[4];
    u8 f8;
} Ent36ed8;

typedef struct {
    u8 pad[0x1828C];
    Ent36ed8 **f1828C;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
extern Ent36ed8 *D_800e13e8[];

s32 func_80036ed8(Ent36ed8 *arg0, Ent36ed8 **arg1, s32 arg2, s32 arg3) {
    Ent36ed8 **p;
    s32 count = 0;

    for (p = D_800e13e8; p != D_800c76b0.f1828C; p++) {
        Ent36ed8 *e = *p;
        if ((e->f0 & 1) && e->f8 == arg2 && e != arg0) {
            count++;
            if (arg1 != NULL && arg3 != 0) {
                *arg1++ = e;
                arg3--;
            }
        }
    }
    return count;
}
