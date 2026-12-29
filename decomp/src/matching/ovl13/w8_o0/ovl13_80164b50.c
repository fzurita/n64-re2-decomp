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
    u8 pad[0x21962];
    u8 unk21962;
} S_800c76b0;

extern s32 func_80033604();
extern S_800c76b0 D_800c76b0;

void ovl13_80164b50(void *arg0, s32 arg1) {
    if (D_800c76b0.unk21962 & 8) {
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x1062);
    } else {
        (*(s32 *)(arg0)) = 0;
    }
    (*(s16 *)((s8 *)(arg0) + (0x28))) = (s16) (arg1 + ((func_80033604() & 0xFF) * 4));
    (*(s16 *)((s8 *)(arg0) + (0x11E))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x2C))) = (s16) ((func_80033604() & 0x7F) + 0x64);
    (*(s16 *)((s8 *)(arg0) + (0x2A))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x111))) = 0x14;
    (*(s16 *)((s8 *)(arg0) + (0x2E))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x30))) = (s16) ((func_80033604() & 0xFF) * 0x10);
    (*(s16 *)((s8 *)(arg0) + (0x32))) = 0;
}
