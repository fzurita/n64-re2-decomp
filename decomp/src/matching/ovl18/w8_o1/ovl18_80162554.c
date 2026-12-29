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
    u8 pad[0x19A5C];
    s32 f19A5C;
} S_c76b0;

extern s32 func_80032bd8();
extern s32 func_80033604(void);
extern s32 ovl18_80162a6c();
extern s32 ovl18_80162b9c();
extern s32 ovl18_80162c90();
extern S_c76b0 D_800c76b0;

void ovl18_80162554(void *arg0) {
    s32 var_v0;
    s8 *temp_s2;

    temp_s2 = (s8 *)arg0 + 0x2B4;
    if (*(u8 *)((s8 *)arg0 + 6) == 0) {
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x1E0) = (func_80033604() & 0x3F) + 0x5A;
        *(s16 *)((s8 *)arg0 + 0x1E2) = -0x12C;
        *(s32 *)arg0 |= 0x08000000;
        *(s8 *)(temp_s2 + 9) = 0;
        *(s8 *)(temp_s2 + 0xA) = 1;
    }
    func_80032bd8(arg0, 0, 0);
    *(u16 *)((s8 *)arg0 + 0x1E2) += 0x28;
    if ((ovl18_80162a6c(arg0, 0) == 0) && (D_800c76b0.f19A5C & 0x10000000)) {
        ovl18_80162a6c(arg0, 1);
    }
    var_v0 = ovl18_80162c90(arg0);
    if (var_v0 != 0) {
        *(s32 *)arg0 &= 0xF7FFFFFF;
        *(s8 *)(temp_s2 + 0xA) = 0;
        if (var_v0 < 0) {
            ovl18_80162b9c(arg0, 0, 0x82);
            *(s16 *)((s8 *)arg0 + 0x1F2) = -1;
            *(s32 *)((s8 *)arg0 + 0x2C) = var_v0 + 0xA;
            *(s32 *)((s8 *)arg0 + 4) = 0x03000000;
            *(s32 *)arg0 |= 0x400;
            return;
        }
        *(s8 *)((s8 *)arg0 + 5) = 1;
        *(s16 *)((s8 *)arg0 + 6) = 0;
        *(s16 *)(temp_s2 + 4) = (func_80033604() & 0x1F) + 0x1E;
        *(s32 *)arg0 &= ~0x400;
        *(s32 *)((s8 *)arg0 + 0x2C) = *(s16 *)((s8 *)arg0 + 0x25E);
    }
}
