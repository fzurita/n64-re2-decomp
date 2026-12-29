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
    u8 f10[12];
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
    u8 pad06[2];
    Elem34 elems[2][256];
    SVec sv[17][17];
    s16 dist[17][17];
    u8 pad7352[0x10F54 - 0x7352];
    s16 f10F54;
    s16 f10F56;
} Ovl10Buf;

extern void func_80042de0(SVec *);
extern void func_80042f9c(SVec *, SVec *, SVec *);
extern void func_8004341c(void *);
extern void func_80043460(void *, void *, void *);
extern void func_80043620(void);
extern void *func_80046208(void *, Elem34 *);

extern void *ovl10_D_8017e754;
extern Ovl10Buf *ovl10_D_8017e8e0;

void ovl10_8017cee8(void) {
    SVec v0, v1, v2, v3;
    s16 i, j;
    Elem34 *p;
    s16 t, c;

    func_80043620();
    ovl10_D_8017e8e0->f02++;
    if (ovl10_D_8017e8e0->f02 >= ovl10_D_8017e8e0->f10F54) {
        for (i = 0; i < 17; i++) {
            j = 0;
            while (j < 17) {
                if (ovl10_D_8017e8e0->f04 != 0) {
                    ovl10_D_8017e8e0->sv[j][i].vy += ovl10_D_8017e8e0->f04;
                }
                j++;
            }
        }
        if (--ovl10_D_8017e8e0->f05 == 0) {
            switch (ovl10_D_8017e8e0->f04) {
            case 4:
                ovl10_D_8017e8e0->f05 = 3;
                break;
            case 3:
                ovl10_D_8017e8e0->f05 = 5;
                break;
            case 2:
                ovl10_D_8017e8e0->f05 = 8;
                break;
            default:
                ovl10_D_8017e8e0->f05 = 1;
                break;
            }
            ovl10_D_8017e8e0->f04 -= (ovl10_D_8017e8e0->f04 != 0);
        }
        p = ovl10_D_8017e8e0->elems[0];
        for (i = 0; i < 16; i++) {
            for (j = 0; j < 16; j++) {
                v0 = (*(ovl10_D_8017e8e0->sv + j))[i];
                v1 = *(SVec *)((u8 *)&(*(ovl10_D_8017e8e0->sv + j))[i] + 136);
                v2 = (*(ovl10_D_8017e8e0->sv + j))[i + 1];
                v3 = (*(ovl10_D_8017e8e0->sv + j + 1))[i + 1];
                func_80042f9c(&v0, &v1, &v2);
                t = ovl10_D_8017e8e0->f02 - ovl10_D_8017e8e0->f10F54;
                func_80043460(p->f04, p->f10, p->f1C);
                func_80042de0(&v3);
                func_8004341c(p->f28);
                v0.vz += (t * i) >> 1;
                v1.vz += (t * i) >> 1;
                v2.vz += (t * (i + 1)) >> 1;
                v3.vz += (t * (i + 1)) >> 1;
                c = (255 - ovl10_D_8017e8e0->dist[j][i]) / 28;
                c += p->f00;
                if (c >= 251) {
                    c = 250;
                }
                p->f00 = c;
                ovl10_D_8017e754 = func_80046208(ovl10_D_8017e754, p);
                p++;
            }
        }
        if (ovl10_D_8017e8e0->f02 > ovl10_D_8017e8e0->f10F54 + 0x30) {
            ovl10_D_8017e8e0->f02 = 0;
            ovl10_D_8017e8e0->f00++;
        }
    }
}
