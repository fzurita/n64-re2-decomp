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

extern s32 func_80032b5c();
extern s32 func_800334c8();
extern f32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl30_80164d04();
void ovl30_80164e34(void *arg0, s32 arg1, s32 arg2) {
    u8 *temp_s3 = (u8 *)arg0 + 0x2B4;
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        (*(u8 *)((u8 *)arg0 + 6)) = 1;
        (*(s32 *)((u8 *)arg0 + 0x1E8)) = 0x04000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80077d18(0xA, arg0);
        return;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (*(*(s32 **)((u8 *)arg0 + 0x214)) & 0x10000) {
            (*(u8 *)((u8 *)arg0 + 0x26F)) &= 0x7F;
            if (ovl30_80164d04(arg0, 1) == 0) {
                temp_s3[0x1C] = 0;
                (*(s32 *)((u8 *)arg0 + 4)) = 0x01070000;
            } else {
                (*(u16 *)((u8 *)arg0 + 6)) = 0x200;
            }
        }
        func_80032b5c(arg0, 0);
        break;
    case 2:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((u8 *)arg0 + 4)) = 0x01020000;
            temp_s3[0x1C] = 0;
        }
        func_80032b5c(arg0, 0);
        break;
    }
}
