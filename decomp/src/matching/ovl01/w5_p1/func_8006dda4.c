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
    u8 pad0[2];
    s8 f02;
    u8 pad1[5];
    u8 f08[4];
    u8 pad2[0x10];
    u8 *f1c;
} Arg6dda4;

typedef struct {
    u8 pad[0x19A5C];
    s32 f19a5c;
} G800c76b0;

typedef struct {
    u8 pad[0xD00C];
    u8 fd00c;
} G800fe288;

extern G800c76b0 D_800c76b0;
extern G800fe288 D_800fe288;

s32 func_8006dda4(Arg6dda4 *arg0) {
    if (D_800c76b0.f19a5c & 0x20) {
        return 2;
    }
    if (D_800fe288.fd00c & 0x80) {
        return 2;
    }
    arg0->f1c += 1;
    arg0->f08[arg0->f02]--;
    return 2;
}
