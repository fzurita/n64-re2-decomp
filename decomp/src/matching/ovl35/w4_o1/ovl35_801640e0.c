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
    u8 pad[0x19C72];
    s16 f19C72;
} S_800c76b0;

extern s32 func_80032b5c();
extern s32 func_80033604();
extern s32 func_80033648();
extern s32 ovl35_801623ac();
extern S_800c76b0 D_800c76b0;

void ovl35_801640e0(void *arg0) {
    s32 var_a2;
    s32 dx;
    s32 dz;

    switch (*(u8 *)((u8 *)arg0 + 7)) {
    case 0:
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(u16 *)((u8 *)arg0 + 0x1F4) = 0xF;
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x03000700;
        var_a2 = 0;
        dx = *(s32 *)((u8 *)arg0 + 0x28) - *(s16 *)((u8 *)arg0 + 0x2DA);
        *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
        if (dx < 0) {
            dx = -dx;
        }
        if (dx < 0x320) {
            dz = *(s32 *)((u8 *)arg0 + 0x30) - *(s16 *)((u8 *)arg0 + 0x2DC);
            if (dz < 0) {
                dz = -dz;
            }
            if (dz < 0x320) {
                var_a2 = 1;
            }
        }
        if (var_a2 == 0) {
            *(u8 *)((u8 *)arg0 + 0x2DE) = 0;
        } else {
            if (++(*(u8 *)((u8 *)arg0 + 0x2DE)) >= 3) {
                *(s32 *)((u8 *)arg0 + 4) = 0x010C0000;
                return;
            }
        }
    case 1:
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0x4B;
        if (!(**(s32 **)((u8 *)arg0 + 0x214) & 0x10000)) {
            *(s16 *)((u8 *)arg0 + 0x1E0) = 0x25;
        }
        func_80032b5c(arg0, 0);
        if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == 0 || (*(s32 *)((u8 *)arg0 + 0x1AC) & 1)) {
            *(u8 *)((u8 *)arg0 + 7) = 2;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x700;
            *(u16 *)((u8 *)arg0 + 0x1F4) = (func_80033604() & 0xF) + 0xF;
        }
        func_80033648(arg0);
        break;
    case 2:
        if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            if (D_800c76b0.f19C72 < 0) {
                *(s32 *)((u8 *)arg0 + 4) = 0x01090000;
            }
        }
        break;
    }
    ovl35_801623ac(arg0);
}
