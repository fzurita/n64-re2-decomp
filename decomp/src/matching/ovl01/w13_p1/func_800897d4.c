typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad0[0x18288];
    u32 *f18288;
} GlobalC76B0;

typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04[0x24];
    s16 vx;             /* 0x028 */
    s16 vy;             /* 0x02A */
    s16 vz;             /* 0x02C */
    s16 rx;             /* 0x02E */
    s16 ry;             /* 0x030 */
    s16 rz;             /* 0x032 */
    u8 pad34[4];
    MATRIX mat;         /* 0x038 */
    u8 pad58[0xB9];
    s8 f111;            /* 0x111 */
    s8 f112;            /* 0x112 */
    u8 pad113[0xB];
    s16 state;          /* 0x11E */
    u8 pad120[4];
    s16 f124;           /* 0x124 */
    s16 f126;           /* 0x126 */
    s16 f128;           /* 0x128 */
} Obj897d4;

extern u8 func_80033604(void);
extern void func_80037780(u32, s32, MATRIX *, s32);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern s32 func_800667d4(s32 *, s32, s32, s32);
extern s32 func_80069f1c(s32 *, s32, s32, s32);
extern void func_80089c3c(MATRIX *, MATRIX *, MATRIX *, s32);

extern GlobalC76B0 D_800c76b0;

void func_800897d4(Obj897d4 *arg0, MATRIX *arg1) {
    MATRIX m1;
    SVECTOR sv;
    MATRIX m2;
    MATRIX m3;
    MATRIX m4;
    u32 *gptr = D_800c76b0.f18288;
    s32 floor_y;

    if (arg0->state == 0) {
        sv.vy = arg0->vx;
        sv.vz = 0;
        sv.vx = 0;
        func_80040e58(&sv, &m1);
        sv.vx = arg0->vz;
        sv.vy = arg0->vy;
        func_8004276c(&m1, &sv, (SVECTOR *)&arg0->vx);
        arg0->state = 3;
        arg0->f112 = 15;
    }

    if (arg0->state >= 2) {
        floor_y = func_80069f1c(&arg0->mat.t[0], 100, 0x2000, 1);
        arg1->t[0] += arg0->vx;
        arg0->vy += arg0->f111;
        arg1->t[1] += arg0->vy;
        arg1->t[2] += arg0->vz;

        if (floor_y < arg1->t[1]) {
            arg0->state--;
            arg1->t[1] = floor_y;
            arg0->vy = (s16)(arg0->vy * -1) >> 2;
            arg0->vx >>= 2;
            arg0->vz >>= 2;
            func_80037780((((*gptr >> 19) & 0x18) << 16) | 0x7D0, func_80033604() * 16, &arg0->mat, 0);
            if (arg0->flags & 0x10) {
                arg0->flags |= 0x2000;
                arg0->f124 = 7000;
                arg0->f128 = 7000;
                arg0->f126 = 0;
                arg0->state = 1;
            }
            if (arg0->state == 1) {
                arg1->t[1] = floor_y;
                arg0->flags &= ~1;
            }
        }

        if (func_800667d4(&arg0->mat.t[0], 100, 1 << (arg0->mat.t[1] / -1800), 0x2000) != 0) {
            arg0->vx >>= 2;
            arg0->vz >>= 2;
            arg0->vx *= -1;
            arg0->vz *= -1;
        }
    }

    if (arg0->f112 >= 0) {
        sv.vx = arg0->rx;
        sv.vy = arg0->ry;
        sv.vz = arg0->rz;
        func_80040e58(&sv, &m2);
        func_80089c3c(&arg0->mat, &m2, &arg0->mat, 0x1000 - (arg0->f112 << 8));
        arg0->f112--;
    }
    (void)m3;
    (void)m4;
}
