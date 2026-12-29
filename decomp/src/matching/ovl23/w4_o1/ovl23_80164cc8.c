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
    s32 pad19AAC;
    s32 f19AB0;
} S_800c76b0;

extern s32 func_80032dbc();
extern s32 func_80033604();
extern s32 func_80036c68();
extern S_800c76b0 D_800c76b0;

void ovl23_80164cc8(void *arg0) {
    switch (*(u8 *)((u8 *)arg0 + 7)) {
    case 0:
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(s16 *)((u8 *)arg0 + 0x1F4) = func_80033604() & 1;
    case 1:
        *(u8 *)((u8 *)arg0 + 7) += func_80036c68(arg0, *(s16 *)((u8 *)arg0 + 0x1F4) + 6, 3, 0);
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 8);
        break;
    case 2:
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
        break;
    }
}
