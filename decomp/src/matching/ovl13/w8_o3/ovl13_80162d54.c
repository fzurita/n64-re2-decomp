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

extern s32 func_80032bd8();
extern s32 func_80032dbc();
extern s32 func_80033604();
extern s32 func_80089d54();
extern s32 ovl13_801661d8();

void ovl13_80162d54(void *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        if (func_80033604() & 1) {
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x03000700;
            *(u8 *)((u8 *)arg0 + 0x2B4) = 2;
        } else {
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x04000700;
            if (!(func_80033604() & 7)) {
                ovl13_801661d8(arg0, 1);
            }
            *(u8 *)((u8 *)arg0 + 0x2B4) = 3;
        }
        *(u8 *)((u8 *)arg0 + 0x2B5) = func_80033604() & 0x1F;
        *(s16 *)((u8 *)arg0 + 0x1E2) = 0;
        *(u8 *)((u8 *)arg0 + 6) = 1;
    case 1:
        func_80032dbc(arg0, *(s16 *)((u8 *)arg0 + 0x260), *(s16 *)((u8 *)arg0 + 0x262), 0x20);
        func_80032bd8(arg0, 0, 0);
        if (*(s16 *)((u8 *)arg0 + 0x1E0) < 0x12C) {
            *(s16 *)((u8 *)arg0 + 0x1E0) += *(u8 *)((u8 *)arg0 + 0x2B4);
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (--(*(u8 *)((u8 *)arg0 + 0x2B5)) == 0xFF) {
            *(u8 *)((u8 *)arg0 + 6) = 0;
        }
        break;
    }
}
