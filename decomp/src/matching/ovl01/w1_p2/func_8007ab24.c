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

extern void func_8008794c(void *, s32, s32);
void func_8007ab24(void *arg0) {
    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x100) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x11A0, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xD38, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x178, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2F0, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x758, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xEB0, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x1318, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xBC0, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), 1);
    }
}
