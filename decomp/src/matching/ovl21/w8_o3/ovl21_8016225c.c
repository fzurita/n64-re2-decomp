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

extern s32 func_80033604();
extern s32 func_80036b84();

void ovl21_8016225c(void *arg0) {
    *(u16 *)((u8 *)arg0 + 0x2BA) |= 8;
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        if (func_80036b84(arg0, 1, 0, 0) != 0) {
            if (!(func_80033604() & 2)) {
                *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            } else {
                *(u8 *)((u8 *)arg0 + 6) += 1;
            }
        }
        break;
    case 1:
        *(u8 *)((u8 *)arg0 + 6) -= func_80036b84(arg0, 0, 0, 0);
        if (*(u8 *)((u8 *)arg0 + 6) != 0) {
            if (!(func_80033604() & 2)) {
                *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            } else {
                *(u8 *)((u8 *)arg0 + 6) -= 1;
            }
        }
        break;
    }
}
