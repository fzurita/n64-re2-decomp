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

extern s32 func_80033604(void);
extern s32 func_80089d54();
extern s32 ovl17_80166cbc();
extern s32 ovl17_80166d58();
extern s32 ovl17_8016741c();
extern s32 ovl17_80167938();

void ovl17_801642b0(void *arg0, s32 arg1, s32 arg2) {
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x1F4) = (func_80033604() & 0xF) + 0x1E;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0x12C;
        *(s16 *)((s8 *)arg0 + 0x1E2) = 0;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x04000300;
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x05000300;
        }
        break;
    case 2:
        ovl17_80166cbc(arg0, 0, 0, 0);
        func_80089d54(arg0, arg1, arg2, 0x400);
        if ((ovl17_80166d58(arg0, *(s16 *)((s8 *)arg0 + 0x2C2)) != 0)
            || (*(u8 *)((s8 *)arg0 + 0xD) != 0xFF)
            || (*(s32 *)((s8 *)arg0 + 0x1AC) & 1)) {
            *(u8 *)((s8 *)arg0 + 6) = 3;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x07000300;
        }
        if (ovl17_8016741c(arg0, 0x7D0, 0x10CC) != 0) {
            *(u8 *)((s8 *)arg0 + 6) = 3;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x07000300;
        }
        break;
    case 3:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            *(s8 *)((s8 *)arg0 + 5) = 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
            *(s8 *)((s8 *)arg0 + 0x2CD) = 0;
        }
        break;
    }
    ovl17_80167938(arg0);
}
