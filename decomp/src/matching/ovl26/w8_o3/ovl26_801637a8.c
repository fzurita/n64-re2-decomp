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

extern void func_80037780();
extern void func_80077d18();
extern s32 func_80089d54();
extern void ovl26_801639d0();

void ovl26_801637a8(void *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    s32 flag;
    u32 p;
    u32 off;
    s32 ang;

    func_80089d54(arg0, arg1, arg2, 0x40);
    flag = **(s32 **)((u8 *)arg0 + 0x214);
    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        if (flag & 0x10000) {
            *(u8 *)((u8 *)arg0 + 7) = 1;
            off = *(u8 *)((u8 *)arg0 + 0x25D) * 0x178;
            p = *(u32 *)((u8 *)arg0 + 0x234);
            ang = *(s16 *)((u8 *)arg0 + 0x66) + *(s16 *)(p + off + 0x5A) + (*(u8 *)((u8 *)arg0 + 0x2CD) << 11);
            sv.vz = 0;
            sv.vy = 0;
            sv.vx = 0;
            func_80037780((*(u8 *)((u8 *)arg0 + 0x2C0) << 16) | 0x1D000C00, (s16)ang, (void *)(p + 0x1060), &sv);
            func_80077d18(3, arg0);
        }
    } else if (flag & 0x20000) {
        ovl26_801639d0(arg0, arg1, arg2);
    }
}
