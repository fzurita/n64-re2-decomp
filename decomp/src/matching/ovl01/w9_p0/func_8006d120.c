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
    u8 a;
    u8 b;
} Pair2;

typedef struct {
    s32 f00;
    u8 pad04[0x292];
    s8 f296;
} Ent6d120;

typedef struct {
    u8 pad0[0x1828C];
    Ent6d120 **f1828C;
    u8 pad18290[0x8CDF];
    u8 f20F6F;
} GlobalC76B0;

typedef struct {
    u8 pad0[0x146C];
    union {
        u32 w;
        struct {
            u8 f146C;
            u8 f146D;
            u8 f146E;
            u8 f146F;
        } b;
    } u;
} Global113AD0;

extern GlobalC76B0 D_800c76b0;
extern Ent6d120 *D_800e13ec[];
extern Pair2 D_80113800[];
extern Global113AD0 D_80113ad0;

void func_8006d120(void) {
    s32 swap;
    Pair2 *p;
    s32 idx;
    u32 target;
    Ent6d120 **ep;

    if ((D_80113ad0.u.w & 0xFFFF0000U) == 0) {
        D_800c76b0.f20F6F = 0xFF;
        return;
    }
    swap = 0;
    p = D_80113800;
    target = D_80113ad0.u.b.f146C;
    for (idx = 0; p->a != 0xFF; p++, idx++) {
        if (p->a == target && (D_80113ad0.u.b.f146D == 0 || D_80113ad0.u.b.f146D == p->b)) {
            goto found;
        }
        if (p->b == target && (D_80113ad0.u.b.f146D == 0 || D_80113ad0.u.b.f146D == p->a)) {
            goto found_swap;
        }
    }
    D_800c76b0.f20F6F = 0xFF;
    return;
found_swap:
    swap = 1;
found:
    D_800c76b0.f20F6F = idx;
    for (ep = D_800e13ec; ep != D_800c76b0.f1828C; ep++) {
        Ent6d120 *e = *ep;
        if (e->f00 & 1) {
            if (e->f296 == D_80113ad0.u.b.f146C) {
                if (swap == 1) {
                    e->f00 |= 0x2000;
                }
            } else if (e->f296 == D_80113ad0.u.b.f146D && swap == 0) {
                e->f00 |= 0x2000;
            }
        }
    }
}
