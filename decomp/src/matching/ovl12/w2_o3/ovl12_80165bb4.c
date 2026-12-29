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
extern s32 func_80089d54();
extern s32 ovl12_8016655c();
void ovl12_80165bb4(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (0x2BC))) == 0) {
        func_80032b5c(arg0, (*(s16 *)((s8 *)(arg0) + (0x1F4))));
        ovl12_8016655c(arg0, 0xA, 0);
    }
    if (func_80089d54(arg0, arg1, arg2, (*(s16 *)((s8 *)(arg0) + (0x1F6)))) != 0) {
        if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x1EA))) << 8) + 0x12000000);
            return;
        }
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    }
}
