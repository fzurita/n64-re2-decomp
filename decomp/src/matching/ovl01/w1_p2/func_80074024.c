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
    u8 pad[0x18288];
    void *ptr;
} Unk74024;
extern Unk74024 D_800c76b0;
s32 func_80074024(u16 *arg0) {
    (*(u16 *)((s8 *)D_800c76b0.ptr + 0x1A8)) = *arg0;
    return 0;
}
