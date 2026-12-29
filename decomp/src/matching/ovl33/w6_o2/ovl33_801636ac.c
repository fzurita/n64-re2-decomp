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
    u8 pad[0x19CB4];
    s32 *f19CB4;
} S_800c76b0;

extern s32 func_80089d54();
extern s32 ovl33_80166704();
extern S_800c76b0 D_800c76b0;
void ovl33_801636ac(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x07001F00;
    case 1:
        ovl33_80166704(arg0, (*(s32 *)((s8 *)(D_800c76b0.f19CB4) + (0x50))) - 0x1F4, (*(s32 *)((s8 *)(D_800c76b0.f19CB4) + (0x54))), 0x40);
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
        }
        break;
    }
}
