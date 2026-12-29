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

extern s32 func_80033604();
extern s32 ovl35_801623ac();
extern S_800c76b0 D_800c76b0;

void ovl35_80162858(void *arg0) {
    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(u16 *)((u8 *)arg0 + 0x1F4) = (func_80033604() & 0xF) + 0xF;
    }
    if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == 0) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
        if (D_800c76b0.f19C72 < 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01090000;
        }
    }
    ovl35_801623ac(arg0);
}
