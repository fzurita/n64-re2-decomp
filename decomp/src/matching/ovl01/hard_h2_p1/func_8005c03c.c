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
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
} Tbl6;

typedef struct {
    u32 f00;
    u8 pad04[4];
    u8 f08[0x20];
    s16 f28;
    s16 f2A;
    s16 f2C;
    u8 pad2E[0xA];
    u8 f38[0x14];
    s32 f4C;
    s32 f50;
    s32 f54;
    s16 f58;
    u8 pad5A[0xB7];
    s8 f111;
    u8 pad112[10];
    s16 f11C;
    u16 f11E;
    u8 pad120[0x58];
} Part178;

typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09[0x1A1];
    u16 f1AA;
    u8 pad1AC[0x88];
    u8 *f234;
} Arg5c03c;

extern u32 func_80033604(void);
extern void func_80040cf4(void *, void *);
extern void func_80040e58(void *, void *);
extern void func_80077adc(u32, void *);
extern u8 D_80110f14[];
extern Tbl6 D_80110f2c[];

void func_8005c03c(Arg5c03c *arg0) {
    u32 t;
    u8 f08;
    Part178 *p;

    t = arg0->f1AA & 0xFFF;
    if (t != 0) {
        t = D_80110f14[t - 1];
        if (t != 0) {
            t--;
            f08 = arg0->f08;
            p = (Part178 *)(arg0->f234 + D_80110f2c[t].f0 * 0x178);
            if (f08 & 1) {
                p += 4;
            }
            if (f08 == 14 || f08 == 65) {
                p += 1;
            }
            if (p->f00 & 1) {
                p->f11C += 20;
                p->f50 += p->f11C;
                if (p->f28 < p->f50) {
                    if (p->f111 != 0) {
                        {
                            s32 c11c;
                            u32 c11e;
                            do {
                                c11c = p->f11C;
                                p->f50 = p->f28;
                                c11e = p->f11E;
                            } while (0);
                            p->f11C = -(c11c / 2);
                            p->f111--;
                            if (c11e & 2) {
                                if (func_80033604() & 1) {
                                    s32 a = p->f2A;
                                    s32 c = p->f2C;
                                    p->f2A = -a;
                                    p->f2C = -c;
                                }
                            }
                        }
                        func_80077adc(0x010E0001, &p->f4C);
                    } else {
                        p->f00 &= ~1;
                    }
                }
                if (p->f111 != 0) {
                    if (p->f11E & 1) {
                        p->f58 = 0x100;
                        func_80040e58(&p->f58, p->f08);
                        func_80040cf4(p->f08, p->f38);
                        p->f4C += p->f2A;
                        p->f54 += p->f2C;
                    }
                }
                if (p->f111 == 0) {
                    p->f58 = 0x100;
                    func_80040e58(&p->f58, p->f08);
                    func_80040cf4(p->f08, p->f38);
                    p->f4C += p->f2A;
                    p->f54 += p->f2C;
                }
            }
        }
    }
}
