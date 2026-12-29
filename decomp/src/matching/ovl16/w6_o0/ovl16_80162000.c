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
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

extern s32 func_80036a30();
extern s32 func_80036b2c();
extern s32 func_800371a4();
void ovl16_80162000(void *arg0) {
    VECTOR v;

    v.vx = (s32) (*(s16 *)((s8 *)(arg0) + (0x2D0)));
    v.vz = (s32) (*(s16 *)((s8 *)(arg0) + (0x2D4)));
    if (!((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0x10) && (func_80036a30((unsigned char *)(arg0) + 0x28, &v, 0x30) != 0)) {
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 0x10);
    }
    if (!((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0x20) && (func_80036b2c((unsigned char *)(arg0) + 0x2C, (*(s16 *)((s8 *)(arg0) + (0x2D2))), 0x30) != 0)) {
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 0x10);
    }
    func_800371a4(arg0, (*(u8 *)((s8 *)(arg0) + (0x2B4))) << 0xA, 0x20);
}
