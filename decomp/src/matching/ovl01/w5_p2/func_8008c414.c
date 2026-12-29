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
    u8 f0;
    u8 pad[3];
} S8c414Slot;

typedef struct {
    u8 pad0[0x21818];
    S8c414Slot f21818[32];
} S8c414C76b0;

typedef struct {
    u8 pad0[0xC];
    u8 f0c;
    u8 f0d;
    u8 pad1[0x26 - 0xE];
    u8 f26;
    u8 f27;
} S8c414Menu;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S8c414Pair;

typedef struct {
    u8 pad0[3];
    u8 cnt;
    S8c414Pair *pairs;
} S8c414Item;

extern S8c414C76b0 D_800c76b0;
extern S8c414Menu D_8012bf98;
extern S8c414Item D_8012ffa8[];

u8 func_8008c414(void) {
    S8c414Menu *m = &D_8012bf98;
    u32 c = m->f0c;
    u32 d = m->f0d;
    u32 vc = D_800c76b0.f21818[c].f0;
    u32 vd = D_800c76b0.f21818[d].f0;
    u32 i = 0;
    S8c414Pair *p;

    if (d != c && vd != 0) {
        u32 cnt = D_8012ffa8[vc].cnt;
        if (cnt != 0) {
            p = D_8012ffa8[vc].pairs;
            do {
                i++;
                if (p->f0 == vd) {
                    goto found;
                }
                p++;
            } while (i < cnt);
        }
    }
    return 0;
found:
    m->f26 = p->f2;
    m->f27 = p->f3;
    return p->f1;
}
