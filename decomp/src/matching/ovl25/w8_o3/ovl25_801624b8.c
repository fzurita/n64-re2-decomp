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
    u8 pad0[0x19AA8];
    s32 f_19AA8;
    s32 f_19AAC;
    s32 f_19AB0;
} GlobalC76B0;

extern s32 func_80032e74();
extern s32 func_80033604();
extern void func_80077d18();
extern void func_80089d54();
extern GlobalC76B0 D_800c76b0;

void ovl25_801624b8(void *arg0, s32 arg1, s32 arg2) {
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((u8 *)arg0 + 0x1E8) = (((func_80033604() & 1) + 1) << 24) + 0xF00;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(u16 *)((u8 *)arg0 + 0x1F4) = (func_80033604() & 0x1F) + 0x3C;
        if (func_80033604() & 1) {
            if (func_80033604() & 1) {
                func_80077d18(0, arg0);
            } else {
                func_80077d18(1, arg0);
            }
        }
    case 1:
        *(s16 *)((u8 *)arg0 + 0x66) += func_80032e74(arg0, D_800c76b0.f_19AA8, D_800c76b0.f_19AB0, 0x20);
        if (*(s16 *)((u8 *)arg0 + 0x66) > *(s16 *)((u8 *)arg0 + 0x2B4) + 0x180) {
            *(s16 *)((u8 *)arg0 + 0x66) = *(s16 *)((u8 *)arg0 + 0x2B4) + 0x180;
        }
        if (*(s16 *)((u8 *)arg0 + 0x66) < *(s16 *)((u8 *)arg0 + 0x2B4) - 0x180) {
            *(s16 *)((u8 *)arg0 + 0x66) = *(s16 *)((u8 *)arg0 + 0x2B4) - 0x180;
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == -1) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01050000;
        }
        break;
    }
}
