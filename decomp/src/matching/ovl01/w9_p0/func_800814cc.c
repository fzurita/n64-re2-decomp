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
    u8 unk0;
    u8 unk1;
} S_11b630;

typedef struct {
    u8 pad0[5];
    s8 unk5;
    u8 unk6;
    u8 pad7;
    u8 unk8;
    u8 pad9[0x1D7];
    s16 unk1E0;
    s16 unk1E2;
    s16 unk1E4;
    u8 pad1E6[2];
    s32 unk1E8;
    u8 pad1EC[0x7B];
    u8 unk267;
    u16 unk268;
} S_arg0;

extern s32 func_80081de8(S_arg0 *);
extern void func_80083758(void *, u32);
extern s32 D_800e8d00;
extern S_11b630 D_8011b630[];

void func_800814cc(S_arg0 *arg0) {
    switch (arg0->unk6) {
    case 0:
        if (arg0->unk8 < 0x10U) {
            arg0->unk1E0 = -D_8011b630[arg0->unk8 + 0x10].unk0;
            arg0->unk1E2 = (-D_8011b630[arg0->unk8 + 0x10].unk0) >> 16;
        } else {
            arg0->unk1E0 = -D_8011b630[arg0->unk8 - 0x40].unk0;
            arg0->unk1E2 = (-D_8011b630[arg0->unk8 - 0x40].unk0) >> 16;
        }
        arg0->unk1E8 = 0x01000700;
        arg0->unk1E4 = 0;
        arg0->unk6 = 1;
    case 1:
        if (func_80081de8(arg0) & 0xFF) {
            func_80083758(&D_800e8d00, arg0->unk267);
            arg0->unk5 = 6;
            arg0->unk6 = 0;
            if (arg0->unk268 & 4) {
                arg0->unk5 = 8;
                arg0->unk6 = 2;
            }
        }
        return;
    }
}
