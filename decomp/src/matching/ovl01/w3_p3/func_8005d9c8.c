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
    u8 pad[0x19A7A];
    u16 unk19A7A;
} S_800c76b0;

extern void func_8005f808(void *, s32);
extern void func_8008cea0(u32, s32);
extern S_800c76b0 D_800c76b0;
void func_8005d9c8(void *arg0) {
    D_800c76b0.unk19A7A &= 0xFFFE;
    func_8005f808(arg0, 0);
    func_8005f808(arg0, 1);
    func_8005f808(arg0, 2);
    func_8008cea0((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
    func_8008cea0((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
    func_8008cea0((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}
