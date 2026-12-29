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
    s32 f00;
    u8 pad04[6];
    s16 f0A;
    u8 pad0C[0xA];
    s16 f16;
    u8 pad18[0x18];
    s32 *f30;
} Elem34;

typedef struct {
    u8 pad00[0x7354];
    Elem34 elems[3][2][128];
} Ovl10Buf;

extern void func_80047914(Elem34 *, u16, u16, u16, u16, u16, u16, u16, u16);
extern Ovl10Buf *ovl10_D_8017e8e0;
extern s32 ovl10_D_8017e8e4;

void ovl10_8017ccec(void) {
    s16 i, j, k, l;
    u16 u, v;
    u16 w, h;
    Elem34 *p;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            v = 0x40;
            p = ovl10_D_8017e8e0->elems[i][j];
            for (k = 0; k < 16; k++) {
                u = 0;
                for (l = 0; l < 8; l++) {
                    p->f16 = 0x95;
                    p->f30 = &ovl10_D_8017e8e4;
                    p->f0A = 0;
                    p->f00 = 2;
                    if (l == 7) {
                        w = 0x1F;
                    } else {
                        w = 0x20;
                    }
                    if (k == 15) {
                        h = 7;
                    } else {
                        h = 8;
                    }
                    func_80047914(p, u, v, (u16)(w + u), v, u, (u16)(h + v), (u16)(w + u), (u16)(h + v));
                    p++;
                    u += 0x20;
                }
                v += 8;
            }
        }
    }
}
