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
extern s32 func_80033604();
extern s32 func_80089d54();
extern S_c76b0 D_800c76b0;

void ovl20_80164c00(void *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = *(u8 *)((s8 *)arg0 + 6);
    switch (temp_v1) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x01003F00;
        *(u8 *)((s8 *)arg0 + 6) = 1U;
        *(u8 *)((s8 *)arg0 + 0x25C) &= 0xFD;
        *(u16 *)((s8 *)arg0 + 0x1F4) = (func_80033604() & 0x1F) + 0x82;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0xA;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
    case 1:
        if (*(s16 *)((s8 *)arg0 + 0x1E0) >= 0x10) {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 4);
        }
        if (*(s16 *)((s8 *)arg0 + 0x1E0) >= 0xB) {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 4);
        }
        func_80089d54(arg0, arg1, arg2, 0x10040);
        func_80032b5c(arg0, 0x800);
        temp_v0 = *(u16 *)((s8 *)arg0 + 0x1F4) - 1;
        *(u16 *)((s8 *)arg0 + 0x1F4) = temp_v0;
        if ((s16)temp_v0 == -1) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        }
        return;
    }
}
