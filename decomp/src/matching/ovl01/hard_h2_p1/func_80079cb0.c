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
    u8 pad0[0x21962];
    u8 f21962;
} S_800c76b0;

typedef struct {
    u8 pad0[0x10];
    s16 f10;
} S_sub;

typedef struct {
    u32 f0;
    u8 pad4[4];
    u8 f8[0x14];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x30];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[6];
    s32 f64;
    u8 pad68[0x40];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    u8 padB8[0xC];
    u16 fC4;
    u16 fC6;
    s32 fC8;
    s32 fCC;
    u8 padD0[0x50];
    S_sub *f120;
    u8 pad124[8];
    s32 f12C;
    u8 pad130[0x48];
} S_part;

typedef struct {
    u8 pad0[0x1AA];
    u16 f1AA;
    u8 pad1AC[0x88];
    S_part *f234;
} S_arg0;

extern void func_80040e58(void *, void *);
extern void func_80066288(S_arg0 *, S_part *);
extern void func_8007ac14(S_arg0 *);
extern void func_8008794c(S_arg0 *, S_part *, s32);
extern S_800c76b0 D_800c76b0;

void func_80079cb0(S_arg0 *arg0) {
    S_part *p;

    arg0->f234[15].f0 = 0;
    if (arg0->f1AA & 0x800) {
        S_part *base = arg0->f234;
        S_part *src = &base[15];
        p = &base[11];
        p->fA8 = src->fA8;
        p->fAC = src->fAC;
        p->fB0 = src->fB0;
        p->fB4 = src->fB4;
        p->fC4 = src->fC4;
        p->fC6 = src->fC6;
        p->fCC = src->fCC;
        p->fC8 = src->fC8;
        base[15].f0 = 0;
        base[11].f0 = 1;
    }
    {
        S_part *base = arg0->f234;
        p = &base[16];
        base[16].f0 = 0;
        p->f64 = base->f64;
        p->f12C = base->f12C;
        p->f1C = base->f1C;
        p->f20 = base->f20;
        p->f24 = base->f24;
        p->f58 = 0;
        p->f5A = 0;
        p->f5C = 0;
        func_80040e58(&base[16].f58, &base[16].f8);
    }
    func_8008794c(arg0, &arg0->f234[0], 0);
    func_8008794c(arg0, &arg0->f234[9], 0);
    func_8008794c(arg0, &arg0->f234[10], 0);
    func_8008794c(arg0, &arg0->f234[12], 0);
    func_8008794c(arg0, &arg0->f234[13], 0);
    p = &arg0->f234[0];
    p->f120->f10 = 0;
    func_80066288(arg0, p);
    p = &arg0->f234[16];
    p->f120->f10 = 0;
    func_80066288(arg0, p);
    if (arg0->f1AA & 0x200) {
        if (D_800c76b0.f21962 & 8) {
            p = &arg0->f234[0];
            p->f120->f10 = 0x1000;
            func_80066288(arg0, p);
            {
                S_part *base = arg0->f234;
                base[16].f0 |= 1;
                p = &base[16];
                p->f120->f10 = 0x1000;
                func_80066288(arg0, p);
            }
        }
        func_8007ac14(arg0);
    }
}
