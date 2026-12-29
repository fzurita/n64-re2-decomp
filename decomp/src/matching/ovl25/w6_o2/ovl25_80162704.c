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
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad2;
    s32 f19AB0;
} S_800c76b0;

extern s32 func_80032dbc();
extern s32 func_80089d54();
extern S_800c76b0 D_800c76b0;
void ovl25_80162704(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    case 1:
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x30);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80089d54(arg0, arg1, arg2, 0x100));
        return;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
        return;
    }
}
