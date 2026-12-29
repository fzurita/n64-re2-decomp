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

extern void func_800341dc();
void ovl35_801658f4(void *arg0) {
    void *temp_s0 = *(void **)((u8 *)arg0 + 0x208);
    switch (*(u8 *)((u8 *)arg0 + 0x2CD)) {
    case 0:
        (*(u8 *)((u8 *)arg0 + 0x2CD)) = 1;
        func_800341dc(temp_s0, 0xAF4FAF00);
        (*(u8 *)((u8 *)arg0 + 0x207)) = 0x5A;
    case 1:
        (*(u16 *)((u8 *)temp_s0 + 4)) += 0xA;
        (*(u16 *)((u8 *)temp_s0 + 6)) += 0xE;
        (*(s8 *)((u8 *)arg0 + 0x207)) -= 1;
        if ((*(s8 *)((u8 *)arg0 + 0x207)) == 0) {
            (*(u8 *)((u8 *)arg0 + 0x2CD)) = 2;
        }
        break;
    case 2:
        break;
    }
}
