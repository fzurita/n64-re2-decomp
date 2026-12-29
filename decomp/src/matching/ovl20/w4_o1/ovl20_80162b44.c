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
    u8 pad[0x18290];
    s32 f18290;
} S_800c76b0;

extern s32 func_80032b5c();
extern s32 func_80032dbc();
extern s32 func_800334c8();
extern s32 func_80083d2c();
extern s32 func_80089d54();
extern S_800c76b0 D_800c76b0;

void ovl20_80162b44(void *arg0, s32 arg1, s32 arg2) {
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x01003F00;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(u8 *)((u8 *)arg0 + 0x25C) &= 0xFD;
    case 1:
        if (*(s16 *)((u8 *)arg0 + 0x1E0) >= 0x10) {
            func_80032dbc(arg0, *(s16 *)((u8 *)arg0 + 0x260), *(s16 *)((u8 *)arg0 + 0x262), 8);
        }
        if (*(s16 *)((u8 *)arg0 + 0x1E0) >= 0xB) {
            func_80032dbc(arg0, *(s16 *)((u8 *)arg0 + 0x260), *(s16 *)((u8 *)arg0 + 0x262), 8);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x40);
        if (func_80083d2c((u8 *)arg0 + 0x28, D_800c76b0.f18290) == 0) {
            *(s16 *)((u8 *)arg0 + 0x1E0) += 0x32;
        }
        func_80032b5c(arg0, 0);
        break;
    }
}
