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

extern void func_80035b84();
extern void func_80077d18();
extern void ovl12_80164d90();
void ovl12_80165b38(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;

    func_80035b84();
    temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2BF))) & 0x3F;
    (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 0U;
    ovl12_80164d90(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0) {
        func_80077d18(7, arg0);
    }
    if (temp_v0 == 2) {
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    }
}
