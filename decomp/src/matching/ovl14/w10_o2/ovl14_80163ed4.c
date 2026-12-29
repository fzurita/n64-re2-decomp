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

extern s32 func_80032c6c();
extern s32 func_80032dbc();
extern s32 func_800334c8();
extern s32 func_80033604(void);
extern s32 func_8008a994();

void ovl14_80163ed4(void *arg0, s32 arg1, s32 arg2) {
    void *v0;
    u32 dist;

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x06050300;
        *(s8 *)((s8 *)arg0 + 0x2CE) = 4;
        *(s16 *)((s8 *)arg0 + 6) = 0x100;
        *(u16 *)((s8 *)arg0 + 0x2C8) |= 2;
    case 1:
        if (func_8008a994(arg0, arg1, arg2, 0x400) != 0) {
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0;
            *(s16 *)((s8 *)arg0 + 6) = 0x200;
        }
        v0 = *(void **)((s8 *)arg0 + 0x2C4);
        func_80032dbc(arg0, *(s32 *)((s8 *)v0 + 0x28), *(s32 *)((s8 *)v0 + 0x30), 0x40);
        break;
    case 2:
        if (*(u32 *)((s8 *)arg0 + 0x28C) < 0x9C4U) {
            *(s32 *)((s8 *)arg0 + 4) = 0x010F0000;
        }
        v0 = *(void **)((s8 *)arg0 + 0x2C4);
        func_80032dbc(arg0, *(s32 *)((s8 *)v0 + 0x28), *(s32 *)((s8 *)v0 + 0x30), 0x40);
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_8008a994(arg0, arg1, arg2, 0x1000) != 0) {
            dist = *(u32 *)((s8 *)arg0 + 0x28C);
            if (dist >= 0x1F41U) {
                *(s8 *)((s8 *)arg0 + 0x2B5) = 1;
                *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
                return;
            }
            if (dist < 0x7D0U) {
                *(s32 *)((s8 *)arg0 + 4) = 0x010F0000;
            } else {
                if (func_80033604() & 3) {
                    *(s16 *)((s8 *)arg0 + 6) = 0x200;
                } else {
                    *(s32 *)((s8 *)arg0 + 0x1E8) = 0;
                    *(s16 *)((s8 *)arg0 + 6) = 0x200;
                }
            }
        }
        func_80032c6c(arg0, 0, 0);
        break;
    case 3:
        *(u8 *)((s8 *)arg0 + 7) += 1;
        if (*(u8 *)((s8 *)arg0 + 7) >= 6U) {
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0;
            *(s16 *)((s8 *)arg0 + 6) = 0x200;
        }
        break;
    }
}
