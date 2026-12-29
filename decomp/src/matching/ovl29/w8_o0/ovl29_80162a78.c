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
    u8 pad0[0x19AA8];
    s32 unk19AA8;
    s32 unk19AAC;
    s32 unk19AB0;
    u8 pad1[0x23B];
    u8 unk19CEF;
} S_800c76b0;

extern s32 func_80032e74();
extern S_800c76b0 D_800c76b0;
void ovl29_80162a78(void *arg0) {
    u8 pad[56];
    s16 temp_s0;
    u32 temp_s2;

    temp_s2 = (*(u32 *)((s8 *)(arg0) + (0x28C)));
    func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x5F4);
    temp_s0 = func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x270);
    if (((s16) func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x400) == 0) && (temp_s2 < 0x5DCU)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2B6))) == 0) {
        if (D_800c76b0.unk19CEF == 0) {
            if ((temp_s0 == 0) && (temp_s2 < 0xBB8U)) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
            }
        }
    }
}
