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
    u8 f00;
    u8 pad01[3];
    u8 f04[12];
    u8 f10[6];
    s16 f16;
    u8 f18[4];
    u8 f1C[12];
    u8 f28[8];
    s32 f30;
} Elem34;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVec;

typedef struct {
    u16 f00;
    s16 f02;
    u8 f04;
    u8 f05;
    s16 f06;
    Elem34 elems[2][256];
    SVec sv[17][17];
    s16 dist[17][17];
    s16 pad7352;
    Elem34 elems2[3][256];
    s16 f10F54;
    s16 f10F56;
} Ovl10Buf;

extern s32 func_800408c0(s32);
extern void func_80042de0(SVec *);
extern void func_80042f9c(SVec *, SVec *, SVec *);
extern void func_8004341c(void *);
extern void func_80043460(void *, void *, void *);
extern void func_80043620(void);
extern void *func_80046208(void *, Elem34 *);
extern void func_80077adc(s32, s32);

extern void *ovl10_D_8017e754;
extern Ovl10Buf *ovl10_D_8017e8e0;

void ovl10_8017d9a0(void) {
    SVec v0, v1, v2, v3;
    s16 rem;
    s16 j, i, k;
    s16 y;
    Elem34 *p;

    func_80043620();
    rem = 100 - ovl10_D_8017e8e0->f06;
    if (rem == 100) {
        func_80077adc(0x01000000, 0);
    }
    if (rem >= 0) {
        for (k = 0; k < 3; k++) {
            p = ovl10_D_8017e8e0->elems2[k];
            for (i = 0; i < 16; i++) {
                for (j = 0; j < 16; j += 2) {
                    v0 = (*(ovl10_D_8017e8e0->sv + j))[i];
                    v1 = *(SVec *)((u8 *)&(*(ovl10_D_8017e8e0->sv + j))[i] + 272);
                    v2 = (*(ovl10_D_8017e8e0->sv + j))[i + 1];
                    v3 = (*(ovl10_D_8017e8e0->sv + j + 2))[i + 1];

                    switch (k) {
                    case 0:
                        if (ovl10_D_8017e8e0->f06 < 5) {
                            p->f00 = ovl10_D_8017e8e0->f06 * 40;
                            y = ovl10_D_8017e8e0->f06 * ovl10_D_8017e8e0->f06 * 14 + 360;
                        } else {
                            p->f00 = 200;
                            y = 600;
                        }
                        v0.vx += 90;
                        v1.vx += 90;
                        v2.vx += 90;
                        v3.vx += 90;
                        break;
                    case 1:
                        {
                            s16 t = ovl10_D_8017e8e0->f06 - 4;
                            if (t >= 0) {
                                if (t < 5) {
                                    p->f00 = t * 40;
                                    y = t * t * 14 + 200;
                                } else {
                                    p->f00 = 200;
                                    y = 440;
                                }
                                v0.vx += 260;
                                v1.vx += 260;
                                v2.vx += 260;
                                v3.vx += 260;
                                v0.vz -= 112;
                                v1.vz -= 112;
                                v2.vz -= 112;
                                v3.vz -= 112;
                            }
                        }
                        break;
                    case 2:
                        {
                            s16 t = ovl10_D_8017e8e0->f06 - 9;
                            if (t >= 0) {
                                if (t < 3) {
                                    p->f00 = t * 40;
                                    y = t * t * 10 + 160;
                                } else {
                                    p->f00 = 200;
                                    y = 320;
                                }
                                v0.vx -= 270;
                                v1.vx -= 270;
                                v2.vx -= 270;
                                v3.vx -= 270;
                                v0.vz -= 84;
                                v1.vz -= 84;
                                v2.vz -= 84;
                                v3.vz -= 84;
                            }
                        }
                        break;
                    }

                    if (p->f00 != 0) {
                        v0.vy = y;
                        v1.vy = y;
                        v2.vy = y;
                        v3.vy = y;
                        v0.vz *= 2;
                        v1.vz *= 2;
                        v2.vz *= 2;
                        v3.vz *= 2;
                        if (ovl10_D_8017e8e0->f06 >= 21) {
                            s32 s = 0x1000 + func_800408c0((k << 16) + (j << 6)) + func_800408c0((k * 7 + j) << 8);
                            s /= 320;
                            s *= (ovl10_D_8017e8e0->f06 - 20);
                            switch ((j >> 1) & 3) {
                            case 0:
                            case 3:
                                {
                                    s32 a = ((s * (i + 1)) / 40) >> 4;
                                    s32 b = ((s * (i + 2)) / 40) >> 4;
                                    v0.vz += a;
                                    v1.vz += a;
                                    v2.vz += b;
                                    v3.vz += b;
                                }
                                break;
                            case 1:
                                {
                                    s32 a = (s * (i + 1)) / 40;
                                    s32 b = (s * (i + 2)) / 40;
                                    v0.vz += a >> 4;
                                    v1.vz += a >> 3;
                                    v2.vz += b >> 4;
                                    v3.vz += b >> 3;
                                }
                                break;
                            case 2:
                                {
                                    s32 a = (s * (i + 1)) / 40;
                                    s32 b = (s * (i + 2)) / 40;
                                    v0.vz += a >> 3;
                                    v1.vz += a >> 4;
                                    v2.vz += b >> 3;
                                    v3.vz += b >> 4;
                                }
                                break;
                            }
                            if (i == 15) {
                                v2.vz += s >> 4;
                                v3.vz += s >> 4;
                            }
                        }
                        func_80042f9c(&v0, &v1, &v2);
                        func_80043460(p->f04, p->f10, p->f1C);
                        func_80042de0(&v3);
                        if (rem < 41) {
                            p->f00 = rem * 6;
                            if (rem < 20) {
                                ovl10_D_8017e8e0->f10F56 = 1;
                                p->f16 = 0xB5;
                                p->f00 = rem * 3;
                            }
                        }
                        func_8004341c(p->f28);
                        ovl10_D_8017e754 = func_80046208(ovl10_D_8017e754, p);
                    }
                    p++;
                }
            }
        }
        ovl10_D_8017e8e0->f06++;
    }
}
