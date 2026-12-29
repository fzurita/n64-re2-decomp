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
extern s32 func_80032dbc();
extern s32 func_80033604();
extern s32 func_80074d64();
extern s32 ovl18_80162c90();
void ovl18_80162308(void *arg0) {
    u16 temp_v0;
    u8 temp_v1;
    void *temp_s1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    temp_s1 = (*(s32 **)((s8 *)(arg0) + (0x2B4)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = (s16) ((func_80033604() & 0x3F) + 0x5A);
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) (func_80033604() & 0x4E);
    case 1:
        func_80032dbc(arg0, (*(s32 *)((s8 *)(temp_s1) + (0x28))), (*(s32 *)((s8 *)(temp_s1) + (0x30))), (*(s8 *)((s8 *)(arg0) + (0x2BF))));
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(s8 *)((s8 *)(arg0) + (0x2BA))));
        (*(s8 *)((s8 *)(arg0) + (0x2BA))) *= -1;
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((s16) temp_v0 == -1) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
        break;
    }
    func_80032b5c(arg0, (*(s8 *)((s8 *)(arg0) + (0x2BA))));
    if (func_80074d64((*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30)))) != 0) {
        (*(s32 *)((s8 *)(arg0) + (0x28))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x34)));
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x36)));
        (*(s32 *)((s8 *)(arg0) + (0x30))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x38)));
        return;
    }
    if (ovl18_80162c90(arg0) == 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}
