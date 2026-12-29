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

extern s32 func_80033680();
extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 func_80052d10();
extern s32 func_80077adc();
extern s32 func_80089d54();
void func_80059b60(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E0))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        func_80077adc(0x04030001, (unsigned char *)(arg0) + 0x28);
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 1;
        func_80052bd0(3, 0);
        func_80052c6c(8, 0xC8, 0);
        func_80052d10(0x5A, 0xC8, 0, 8);
        
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80089d54(arg0, arg1, arg2, 0x200));
        break;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
        break;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x1EA))) == 0) {
        func_80033680(arg0, 0, 1);
    }
}
