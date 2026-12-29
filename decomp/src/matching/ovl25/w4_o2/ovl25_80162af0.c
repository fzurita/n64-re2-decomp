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
    u8 pad[0x19CEF];
    u8 f19CEF;
} S_c76b0;
extern s32 func_80089d54();
extern S_c76b0 D_800c76b0;
void ovl25_80162af0(void *arg0, s32 arg1, s32 arg2) {
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        (*(s32 *)((u8 *)arg0 + 0x1E8)) = 0x05000F00;
        (*(u8 *)((u8 *)arg0 + 6)) = 1;
        break;
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (!(D_800c76b0.f19CEF & 0x80)) {
            (*(u8 *)((u8 *)arg0 + 6)) = 2;
        }
        break;
    case 2:
        (*(s32 *)((u8 *)arg0 + 4)) = 0x01010000;
        break;
    }
}
