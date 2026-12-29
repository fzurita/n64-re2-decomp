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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} Ovl35Tbl1;

extern void func_80037780();
extern void ovl35_801664b0();
extern Ovl35Tbl1 ovl35_D_80166858[];
extern s16 ovl35_D_801668ac[];

void ovl35_801663a4(void *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv1;
    SVECTOR sv2;
    s16 *q;
    s32 idx;
    Ovl35Tbl1 *t1;
    s32 id;
    u8 *p;

    q = &ovl35_D_801668ac[arg2 * 4];
    idx = *q++;
    id = arg1 & 0x7F;
    t1 = &ovl35_D_80166858[id];
    p = *(u8 **)((u8 *)arg0 + 0x234) + idx * 0x178;
    if (!(arg1 & 0x80)) {
        sv1.vx = *q++;
        sv1.vy = *q++;
        sv1.vz = *q;
        func_80037780(((t1->b0 & 0x7F) << 24) | ((t1->b1 + t1->h2) << 16) | t1->h4, *(s16 *)((u8 *)arg0 + 0x66), p + 0x38, &sv1);
    } else {
        sv1.vx = *(s16 *)(p + 0x4E);
        sv1.vy = *(s16 *)((u8 *)arg0 + 0x25E);
        sv1.vz = *(s16 *)(p + 0x56);
        sv2.vx = q[0];
        sv2.vy = 0;
        sv2.vz = q[2];
        ovl35_801664b0(arg0, id, &sv1, &sv2);
    }
}
