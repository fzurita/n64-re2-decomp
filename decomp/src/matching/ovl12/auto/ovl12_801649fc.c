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

extern s32 ovl12_8016313c();
void ovl12_801649fc(void *arg0) {
    if (ovl12_8016313c() != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 0xD;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
}
