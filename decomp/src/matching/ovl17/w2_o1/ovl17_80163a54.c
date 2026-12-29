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
extern s32 func_80089d54();
extern s32 ovl17_80166cbc();
extern s32 ovl17_80167938();
void ovl17_80163a54(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x64;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000300;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) != 0) {
        ovl17_80166cbc(arg0, 0, 0, 0);
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) - 1);
    }
    func_80089d54(arg0, arg1, arg2, 0x400);
    ovl17_80167938(arg0);
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(u8 *)((s8 *)(arg0) + (5))) = (u8) (*(u8 *)((s8 *)(arg0) + (0x2CD)));
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((func_80033604() & 0xF) + 0xF);
    }
}
