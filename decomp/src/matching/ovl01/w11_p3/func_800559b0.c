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
    u8 pad0[0x19A5C];
    u32 f19A5C;
    s32 f19A60;
    u8 pad19A64[0x16];
    u16 f19A7A;
    u8 pad19A7C[0x2B8];
    u16 f19D34;
    u8 f19D36;
} S_800c76b0;

typedef struct {
    u8 pad0[0x60];
    s32 f60;
    u8 pad64[0x68];
    u32 fCC;
} S_f234;

typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5[3];
    u8 f8;
    u8 pad9[0x5D];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[2];
    u16 f1AA;
    u8 pad1AC[0x3D];
    u8 f1E9;
    u8 pad1EA[8];
    s16 f1F2;
    u8 pad1F4[0xA];
    s16 f1FE;
    u8 pad200[0x18];
    s32 f218;
    u8 pad21C[0x18];
    S_f234 *f234;
    u8 pad238[0x37];
    u8 f26F;
} S_arg0;

extern void func_80034280(S_arg0 *, s32);
extern void func_80057718(S_arg0 *, s32, s32);
extern void func_80059ed8(s32);
extern void func_8005c03c(S_arg0 *);
extern void func_8005c27c(S_arg0 *);
extern void func_8005c32c(S_arg0 *);
extern void func_8005fce0(S_arg0 *);
extern S_800c76b0 D_800c76b0;
extern u8 D_8010dc01;
extern void (*D_8010dc10[])(S_arg0 *, s32, s32);
extern s32 D_8010dc34;

void func_800559b0(S_arg0 *arg0) {
    s32 pad[2];
    (void)&pad;
    if (D_8010dc34 != 0) {
        func_80059ed8(1000);
    }
    if (D_800c76b0.f19A60 >= 0) {
        D_800c76b0.f19A5C &= ~0x80;
        D_800c76b0.f19A7A &= 0xFFE0;
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        if (arg0->f8 == 0xD) {
            S_f234 *p = arg0->f234;
            u32 v = (u32)((arg0->f1F2 << 15) / arg0->f1FE) >> 8;
            u32 rgb = (v << 16) | (v << 8);
            p->f60 = rgb + 0x80;
            p->fCC = rgb | 0x800000FF;
            if (arg0->f1F2 < 0) {
                p->f60 = 0x80;
                p->fCC = 0x800000FF;
            }
            if (D_800c76b0.f19D34 != 0) {
                if (!(arg0->f1E9 & 1)) {
                    D_8010dc01++;
                }
                if (D_8010dc01 >= 0x41) {
                    D_8010dc01 = 0x40;
                }
            } else if (D_8010dc01 != 0 && !(arg0->f1E9 & 1)) {
                D_8010dc01--;
            }
            p->f60 += D_8010dc01 << 16;
        }
        if (D_800c76b0.f19D34 != 0) {
            if (--D_800c76b0.f19D36 == 0xFF) {
                D_800c76b0.f19D36 = 0x1E;
                if (arg0->f1F2 >= 2) {
                    arg0->f1F2--;
                }
            }
        }
        D_8010dc10[arg0->f4](arg0, arg0->f1A4, arg0->f218);
        func_80057718(arg0, 0x1B58, 0x5DC);
        func_80034280(arg0, arg0->f66);
        if ((arg0->f1AA & 0xFFF) == 0xC) {
            func_8005fce0(arg0);
        }
        func_8005c27c(arg0);
        func_8005c32c(arg0);
        func_8005c03c(arg0);
    }
}
