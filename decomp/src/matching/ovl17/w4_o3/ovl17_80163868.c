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
    s32 d[8];
} Block32;

extern s32 func_80089d54();
extern Block32 ovl17_D_80167d10[];
void ovl17_80163868(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) & 1) {
        (*(s16 *)((s8 *)(arg0) + (0x68))) = 0;
        (*(u16 *)((s8 *)(arg0) + (0x64))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x66)));
    } else {
        (*(u16 *)((s8 *)(arg0) + (0x64))) = 0U;
        (*(s16 *)((s8 *)(arg0) + (0x68))) = 0x400;
    }
    *(Block32 *)((u8 *)arg0 + 0x120) = ovl17_D_80167d10[2];
    (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x2C2))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x300;
    func_80089d54(arg0, arg1, arg2, 0x400);
}
