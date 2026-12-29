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
    s32 m[8];
} Mat32;

typedef struct {
    s32 f0;
    u8 pad4[4];
    Mat32 mat;
    s32 f28; /* wait: 8 + 32 = 0x28 */
} Dummy;

typedef struct {
    s32 f0;
    u8 pad4[4];
    Mat32 f8;
    u8 pad28[0x30];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[6];
    void *f64;
    u8 pad68[0xA9];
    s8 f111;
    s8 f112;
    u8 pad113[9];
    s16 f11C;
    s16 f11E;
    u8 pad120[0xC];
    void *f12C;
} Slot5aa30;

extern Mat32 D_800e9028;

void func_8005aa30(void *arg0) {
    u8 *temp_a1;
    u8 *temp_a0;
    u8 *var_v1;

    temp_a1 = *(u8 **)((s8 *)arg0 + 0x234);
    var_v1 = temp_a1 + 0x1780;
    *(Mat32 *)(temp_a1 + 0x1788) = D_800e9028;
    temp_a0 = temp_a1 + 0x1028;
    if ((*(u8 *)((s8 *)arg0 + 8)) & 1) {
        var_v1 = temp_a1 + 0x1D60;
        *(s32 *)(var_v1 + 0x1C) = -0xD6;
        *(s32 *)(var_v1 + 0x20) = 0x188;
        *(s32 *)(var_v1 + 0x24) = 0;
    } else {
        *(s32 *)(var_v1 + 0x1C) = -0xC5;
        *(s32 *)(var_v1 + 0x20) = 0x18B;
        *(s32 *)(var_v1 + 0x24) = -1;
    }
    *(s32 *)(var_v1) = 1;
    *(s16 *)(var_v1 + 0x11C) = 0;
    *(s8 *)(var_v1 + 0x111) = 0;
    *(s8 *)(var_v1 + 0x112) = 0;
    *(s16 *)(var_v1 + 0x11E) = 0;
    *(void **)(var_v1 + 0x64) = temp_a0 + 0x38;
    *(void **)(var_v1 + 0x12C) = temp_a0;
    *(s16 *)(var_v1 + 0x58) = 0;
    *(s16 *)(var_v1 + 0x5A) = 0;
    *(s16 *)(var_v1 + 0x5C) = 0;
}
