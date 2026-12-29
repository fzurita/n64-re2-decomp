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
    s32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28[3];
    u8 pad34[0x1AC];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[4];
    u16 f1F0;
    u8 pad1F2[0x6A];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Obj593d0;

typedef struct {
    s32 f00;
    u8 pad04;
    u8 f05;
    u8 f06;
    u8 pad07[0x21];
    s32 f28[3];
    u8 pad34[0x1AC];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1E9[0];
} _Unused;

extern void func_80032b5c(void *, s32);
extern void func_800551e0(void);
extern void func_80077adc(s32, void *);
extern u32 func_80089d54(void *, s32, s32, s32);

void func_800593d0(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1 = *(u8 *)((u8 *)arg0 + 6);

    switch (temp_v1) {
    case 0:
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
        *(s32 *)((u8 *)arg0 + 0x1E8) = (((*(u8 *)((u8 *)arg0 + 5) & 1) + 3) << 24) + 0x300;
        *(s32 *)((u8 *)arg0 + 0x1E0) = ((*(u8 *)((u8 *)arg0 + 5) & 1) * 400) - 200;
        *(u8 *)((u8 *)arg0 + 0x26F) |= 0x80;
        func_80077adc((((*(u8 *)((u8 *)arg0 + 5) & 1) + 1) << 16) | 0x04000001, (u8 *)arg0 + 0x28);
        *(u8 *)((u8 *)arg0 + 0x25C) |= 0x12;
        *(s32 *)arg0 &= ~4;
    case 1:
        if (*(u8 *)((u8 *)arg0 + 0x1EA) != 0) {
            func_80032b5c(arg0, 0);
        }
        *(u8 *)((u8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        return;
    case 2:
        func_800551e0();
        *(s32 *)((u8 *)arg0 + 4) = 0x01000000;
        *(u8 *)((u8 *)arg0 + 0x26F) = 0;
        *(u8 *)((u8 *)arg0 + 0x25C) &= 0xED;
        *(u16 *)((u8 *)arg0 + 0x1F0) |= 2;
        return;
    }
}
