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

extern void *func_8002fc78(void *, s32);
extern s32 func_8002fcd8(void);
extern void func_8002fcec(void *);
extern s32 func_8002fd38();
extern s32 func_8002fef4();
extern s32 func_8002ffec();
extern s32 func_8003011c();
extern s32 func_8003025c();
extern s32 func_80030324();
extern s32 func_800303ec();
extern s32 func_800308ec();
extern s32 func_80030a3c();
extern s32 func_80030b8c();
extern void func_80030d0c();
typedef struct {
    void (*err)(void *);
    u8 pad4[0x10];
    s32 f14;
    s32 f18;
} Err_30d68;
typedef struct {
    Err_30d68 *err;
    void *f4;
} Ctx_30d68;
typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void *fC;
    void *f10;
    void *f14;
    void *f18;
    void *f1C;
    void *f20;
    void *f24;
    void *f28;
    s32 f2C;
    s32 f30[2];
    s32 f38[2];
    s32 f40;
    s32 f44;
    s32 f48;
} Mem_30d68;
void func_80030d68(Ctx_30d68 *arg0) {
    s32 max_mem;
    Mem_30d68 *mem;
    s32 i;
    arg0->f4 = NULL;
    max_mem = func_8002fcd8();
    mem = (Mem_30d68 *)func_8002fc78(arg0, 0x50);
    if (mem == NULL) {
        func_8002fcec(arg0);
        arg0->err->f14 = 0x2E;
        arg0->err->f18 = 0;
        arg0->err->err(arg0);
    }
    mem->f0 = (void *)func_8002fd38;
    mem->f4 = (void *)func_8002fef4;
    mem->f8 = (void *)func_8002ffec;
    mem->fC = (void *)func_8003011c;
    mem->f10 = (void *)func_8003025c;
    mem->f14 = (void *)func_80030324;
    mem->f18 = (void *)func_800303ec;
    mem->f1C = (void *)func_800308ec;
    mem->f20 = (void *)func_80030a3c;
    mem->f24 = (void *)func_80030b8c;
    mem->f28 = (void *)func_80030d0c;
    mem->f2C = max_mem;
    for (i = 1; i >= 0; i--) {
        mem->f30[i] = 0;
        mem->f38[i] = 0;
    }
    mem->f40 = 0;
    mem->f44 = 0;
    mem->f48 = 0x50;
    arg0->f4 = mem;
}
