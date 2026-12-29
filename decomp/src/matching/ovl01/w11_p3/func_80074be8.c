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
    u32 f0;
    u8 pad4[0x1A4];
    s16 f1A8;
    u8 pad1AA[0x1BE];
} S_obj;

typedef struct {
    u8 pad0[2];
    u8 f2;
} S_rdt;

typedef struct {
    u8 pad0[0x1827C];
    S_rdt *f1827C;
    u8 pad18280[0xC];
    S_obj **f1828C;
    u8 pad18290[0x17CC];
    u32 f19A5C;
    u8 pad19A60[0x1C8];
    s16 f19C28;
    u8 pad19C2A[0x48];
    s16 f19C72;
    u8 pad19C74[0xC8];
    S_obj *f19D3C;
} S_800c76b0;

typedef struct {
    u8 pad0[0x2C0];
    S_obj *f2C0[1];
} S_800e1130;

extern void func_800736b0(void *, s32, s32);
extern S_800c76b0 D_800c76b0;
extern S_800e1130 D_800e1130;
extern S_obj D_800e18f8[];

void func_80074be8(void) {
    S_obj **pp;
    S_obj *p;
    S_obj *end;

    if (D_800c76b0.f19C72 >= 0) {
        D_800c76b0.f19C28 = 0;
        if (D_800c76b0.f19A5C & 0x200000) {
            func_800736b0(&D_800e1130, 1, 0x10);
        }
        func_800736b0(&D_800e1130, 1, 0);
        for (pp = D_800e1130.f2C0; pp != D_800c76b0.f1828C; pp++) {
            p = *pp;
            if (p->f0 & 1) {
                p->f1A8 = 0;
                func_800736b0(p, 2, 0);
            }
        }
        p = D_800e18f8;
        end = &p[D_800c76b0.f1827C->f2];
        while (p < end) {
            if (p->f0 & 1) {
                p->f1A8 = 0;
                func_800736b0(p, 4, 0);
            }
            p++;
        }
        if (D_800c76b0.f19D3C->f0 & 1) {
            D_800c76b0.f19D3C->f1A8 = 0;
            func_800736b0(D_800c76b0.f19D3C, 8, 0);
        }
    }
}
