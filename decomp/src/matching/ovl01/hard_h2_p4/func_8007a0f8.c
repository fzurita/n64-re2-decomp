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
    u8 pad0[0xC];
    s16 f0c;
} Sub120;

typedef struct {
    s32 f00;
    u8 pad04[4];
    s32 f08[5];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x30];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[6];
    s32 f64;
    u8 pad68[0xB8];
    Sub120 *f120;
    u8 pad124[8];
    s32 f12C;
    u8 pad130[0x48];
} Part7a0f8;

typedef struct {
    u8 pad0[0x1AA];
    u16 f1AA;
    u8 pad1AC[0x88];
    Part7a0f8 *f234;
} Arg7a0f8;

typedef struct {
    u8 pad0[0x21962];
    u8 f21962;
} GlobalC76B0;

extern void func_80040e58(s16 *, s32 *);
extern void func_80066288(Arg7a0f8 *, Part7a0f8 *);
extern void func_8008794c(Arg7a0f8 *, Part7a0f8 *, s32);
extern GlobalC76B0 D_800c76b0;

void func_8007a0f8(Arg7a0f8 *arg0) {
    Part7a0f8 *base = arg0->f234;
    Part7a0f8 *p = &base[15];
    Sub120 *sub;

    p->f00 = 0;
    p->f64 = base->f64;
    p->f12C = base->f12C;
    p->f1C = base->f1C;
    p->f20 = base->f20;
    p->f24 = base->f24;
    p->f58 = 0;
    p->f5A = 0;
    p->f5C = 0;
    func_80040e58(&p->f58, p->f08);
    func_8008794c(arg0, arg0->f234, 0);
    func_8008794c(arg0, &arg0->f234[9], 0);
    func_8008794c(arg0, &arg0->f234[12], 0);
    p = arg0->f234;
    sub = p->f120;
    sub->f0c = 0;
    func_80066288(arg0, p);
    p = &arg0->f234[15];
    sub = p->f120;
    sub->f0c = 0;
    func_80066288(arg0, p);
    if (arg0->f1AA & 0x200) {
        if (D_800c76b0.f21962 & 8) {
            p = arg0->f234;
            sub = p->f120;
            sub->f0c = 0x1000;
            func_80066288(arg0, p);
            p = &arg0->f234[15];
            p->f00 |= 1;
            sub = p->f120;
            sub->f0c = 0x1000;
            func_80066288(arg0, p);
        }
        arg0->f1AA |= 0x100;
    }
}
