typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct MemMgr28f04 {
    void *(*alloc_small)(void *, s32, u32);
} MemMgr28f04;

typedef struct Sub28f04 {
    s32 f00;
    s32 f04;
    void *f08;
    void *f0C;
    void *f10;
    void *f14;
    void *f18;
    s32 f1C;
    void *f20;
} Sub28f04;

typedef struct CInfo28f04 {
    u8 pad0[4];
    MemMgr28f04 *mem;
    u8 pad8[0xC];
    Sub28f04 *f14;
} CInfo28f04;

extern void func_80028db0(void);
extern void func_80028dc0(void);
extern void func_80028e84(void);
extern void func_8002cfdc(void);
extern void func_80028efc(void);

void func_80028f04(CInfo28f04 *arg0, s32 arg1) {
    Sub28f04 *s0;
    if (arg0->f14 == NULL) {
        s0 = (Sub28f04 *)arg0->mem->alloc_small(arg0, 0, 0x28);
        arg0->f14 = s0;
        s0->f20 = arg0->mem->alloc_small(arg0, 0, 0xA000);
    }
    s0 = arg0->f14;
    s0->f08 = func_80028db0;
    s0->f0C = func_80028dc0;
    s0->f10 = func_80028e84;
    s0->f14 = func_8002cfdc;
    s0->f18 = func_80028efc;
    s0->f1C = arg1;
    s0->f04 = 0;
    s0->f00 = 0;
}
