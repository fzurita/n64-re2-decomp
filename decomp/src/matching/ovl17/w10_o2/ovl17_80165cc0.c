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
    s32 w[8];
} Copy32;

extern s32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl17_80165a88();
extern s32 ovl17_80166cbc();
extern s32 ovl17_8016703c();
extern s32 ovl17_801679f4();
extern Copy32 ovl17_D_80167d10;

void ovl17_80165cc0(void *arg0, s32 arg1, s32 arg2) {
    u8 *s1;
    s32 v0;
    s32 v1;

    s1 = (u8 *)arg0 + 0x2B4;
    ovl17_80166cbc(arg0, *(s16 *)((s8 *)arg0 + 0x1F4), *(s16 *)((s8 *)arg0 + 0x1F6), 0);
    *(u16 *)((s8 *)arg0 + 0x1E0) += 0x28;
    if (ovl17_801679f4(arg0, 0x190, 0, 0) != 0) {
        v0 = *(u8 *)((s8 *)arg0 + 0x2CC);
        *(s16 *)((s8 *)arg0 + 0x64) = 0;
        *(s16 *)((s8 *)arg0 + 0x68) = 0;
        *(s8 *)((s8 *)arg0 + 6) = 2;
        *(s16 *)((s8 *)arg0 + 0x66) = -(*(u16 *)((s8 *)arg0 + 0x2C2) + ((v0 << 10) * (v0 & 1)));
        s1[0xA] = 0;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x0C090000;
        *(s32 *)arg0 |= 0x42;
        func_80089d54(arg0, arg1, arg2, 0x200);
        *(Copy32 *)((s8 *)arg0 + 0x120) = ovl17_D_80167d10;
        s1[0xD] = 0;
        func_80077d18((*(s8 *)((s8 *)arg0 + 0x2D6) < 0) ? 6 : 5, arg0);
        ovl17_80165a88(arg0);
        if ((s8)s1[0x22] < 0) {
            v1 = s1[0x24];
            if (v1 >= 9 && (v1 < 0xB || v1 == 0x10)) {
                ovl17_8016703c(arg0, 0, 7);
            }
        }
    }
}
