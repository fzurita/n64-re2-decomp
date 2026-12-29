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
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern s32 func_8006a7ec();
extern void func_8008383c();
extern SVECTOR ovl16_D_80166f58;
extern Vec3s ovl16_D_801671c4[][4];
extern Vec3s ovl16_D_80167538;

void ovl16_801620a4(void *arg0) {
    SVECTOR sv;
    s32 row;

    sv = ovl16_D_80166f58;
    func_8008383c(*(s16 *)((s8 *)arg0 + 0x66), *(s32 *)((s8 *)arg0 + 0x70), &sv, &sv);
    *(s32 *)((s8 *)arg0 + 0x28) = *(s16 *)((s8 *)arg0 + 0x2D0) + sv.vx;
    *(s32 *)((s8 *)arg0 + 0x2C) += sv.vy;
    *(s32 *)((s8 *)arg0 + 0x30) = *(s16 *)((s8 *)arg0 + 0x2D4) + sv.vz;
    row = func_8006a7ec(*(s32 *)((s8 *)arg0 + 0x70));
    ovl16_D_80167538.x = ovl16_D_801671c4[row][*(u8 *)((s8 *)arg0 + 0x2B4)].x;
    ovl16_D_80167538.y = ovl16_D_801671c4[row][*(u8 *)((s8 *)arg0 + 0x2B4)].y;
    ovl16_D_80167538.z = ovl16_D_801671c4[row][*(u8 *)((s8 *)arg0 + 0x2B4)].z;
    *(s32 *)arg0 &= ~8;
}
