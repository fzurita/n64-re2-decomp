typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

extern void func_80048a40(s32, void *);
extern void func_80048d90(void *);
void func_80049394(s32 arg0) {
    f32 sp10[12];
    f32 *p = sp10;
    func_80048d90(p);
    func_80048a40(arg0, p);
}
