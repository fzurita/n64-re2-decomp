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
    void (*fn)(void);
    u8 pad[0x10];
    s32 f14;
    s32 f18;
} Err;

typedef struct {
    u8 pad[0x40];
    void *f40;
} Mem;

typedef struct {
    Err *err;
    Mem *mem;
} Ctx;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 pad[0x10];
    s32 f20;
    void *f24;
} Node;

extern Node *func_8002fd38(Ctx *, s32, s32);
extern s32 func_80030edc(s32, s32);

void func_8003025c(Ctx *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Mem *mem = arg0->mem;
    Node *node;

    if (arg1 != 1) {
        do {
            arg0->err->f14 = 0xB;
            arg0->err->f18 = arg1;
            arg0->err->fn();
        } while (0);
    }
    arg3 = func_80030edc(arg3, arg4);
    node = func_8002fd38(arg0, arg1, 0x74);
    node->f0 = 0;
    node->f4 = arg3;
    node->f8 = arg2;
    node->fC = arg4;
    node->f20 = 0;
    node->f24 = mem->f40;
    mem->f40 = node;
}
