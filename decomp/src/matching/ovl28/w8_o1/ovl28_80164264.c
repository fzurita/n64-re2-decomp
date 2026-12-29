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
} S_c76b0;

extern s32 func_80032b5c();
extern s32 func_80032dbc();
extern s32 func_800334c8();
extern s32 func_80089d54();
extern S_c76b0 D_800c76b0;

void ovl28_80164264(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = *(u8 *)((s8 *)arg0 + 6);
    switch (temp_v1) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x11000700;
        *(u8 *)((s8 *)arg0 + 6) = 1U;
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x40);
        *(u16 *)((s8 *)arg0 + 0x2B8) |= 1;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
            *(s8 *)((s8 *)arg0 + 0x2B6) = 0xA;
            *(u16 *)((s8 *)arg0 + 0x2B8) |= 1;
        }
        func_80032b5c(arg0, 0);
        return;
    }
}
