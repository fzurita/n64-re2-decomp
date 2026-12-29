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

extern void ovl26_80165310(void *, s32, s32);
extern void ovl26_8016561c(void *, s32, s32);
extern void ovl26_801656c0(void *);
void ovl26_80165b8c(void *arg0, s32 arg1, s32 arg2) {
    u32 i;
    if ((*(u8 *)((u8 *)arg0 + 6)) == 0) {
        ovl26_8016561c(arg0, arg1, arg2);
        (*(u8 *)((u8 *)arg0 + 0x2C1)) = 0x45;
        (*(u8 *)((u8 *)arg0 + 0x2C3)) = 3;
        ovl26_80165310(arg0, 8, 4);
        for (i = 0; i < 26; i++) {
            s32 off = i * 0x178;
            *(s32 *)((*(s32 *)((u8 *)arg0 + 0x234)) + off + 0x60) = 0x3F2F5F;
        }
        return;
    }
    ovl26_801656c0(arg0);
}
