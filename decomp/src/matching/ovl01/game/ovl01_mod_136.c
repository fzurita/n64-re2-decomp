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
    u8 pad[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} S48;

extern f32 func_80048590();
extern f32 func_80048d90();
void func_800498ec(s32 arg0) {
    S48 sp10;
    S48 *p = &sp10;

    sp10.unk24 = 0;
    sp10.unk28 = 0;
    sp10.unk2C = 0;
    func_80048d90(p);
    func_80048590(arg0, p);
}
