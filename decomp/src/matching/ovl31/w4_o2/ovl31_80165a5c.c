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
    u8 pad[0x19C72];
    s16 f19C72;
} S_c76b0;
extern s32 func_80032b5c();
extern s32 func_800334c8();
extern s32 func_80089d54();
extern S_c76b0 D_800c76b0;
void ovl31_80165a5c(void *arg0, s32 arg1, s32 arg2) {
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        (*(s32 *)((u8 *)arg0 + 0x1E8)) = 0x12000F00;
        (*(u8 *)((u8 *)arg0 + 6)) = 1;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((u8 *)arg0 + 4)) = 0x01030000;
            if (D_800c76b0.f19C72 < 0) {
                (*(s32 *)((u8 *)arg0 + 4)) = 0x010A0000;
            }
        }
        func_80032b5c(arg0, 0);
        break;
    }
}
