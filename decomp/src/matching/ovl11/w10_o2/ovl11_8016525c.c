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

extern s32 func_800331fc();
extern s32 func_8003331c();
extern s32 func_80033604(void);
extern s32 func_80077d18();
extern s32 func_80089d54();
extern s32 D_800e1130;

void ovl11_8016525c(void *arg0, s32 arg1, s32 arg2) {
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x18000F00;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        func_800331fc(&D_800e1130, arg1, arg2, 0);
        func_80077d18((func_80033604() & 1) ? 10 : 11, arg0);
        *(u8 *)((s8 *)arg0 + 0x26F) |= 0x80;
    case 1:
        func_8003331c(arg0, arg1, arg2, 0);
        *(u8 *)((s8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        *(s32 *)((s8 *)arg0 + 4) = 0x01080000;
        *(u16 *)((s8 *)arg0 + 0x1AA) |= 0x4000;
        break;
    }
}
