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
    u8 pad0[0x2A];
    s16 x;
    u8 pad1[6];
    s16 z;
} PosWork;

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
} Ovl36Tbl;

extern s32 func_80032d14();
extern void func_80037780();
extern PosWork D_800e1130;
extern s32 D_800e9028;
extern Ovl36Tbl ovl36_D_801630b0[];

void ovl36_80162e00(void *arg0, u8 arg1, u8 arg2) {
    SVECTOR sv;
    Ovl36Tbl *tbl;
    s16 ang;
    u8 *p;
    u32 id;

    tbl = &ovl36_D_801630b0[arg2];
    ang = func_80032d14(*(s16 *)((u8 *)arg0 + 0x2A), *(s16 *)((u8 *)arg0 + 0x32), D_800e1130.x, D_800e1130.z);
    p = *(u8 **)((u8 *)arg0 + 0x234) + arg1 * 0x178;
    id = (tbl->b0 & 0x7F) << 24;
    sv.vx = *(s16 *)(p + 0x4E);
    sv.vy = *(s16 *)(p + 0x52);
    sv.vz = *(s16 *)(p + 0x56);
    id |= (tbl->b1 + tbl->h2) << 16;
    id |= tbl->h4;
    func_80037780(id, ang, &D_800e9028, &sv);
}
