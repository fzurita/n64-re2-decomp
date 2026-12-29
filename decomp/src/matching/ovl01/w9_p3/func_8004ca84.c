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
    u16 f0;
    s16 f2;
    u8 pad4[4];
    u8 thread[0x1B0];
    void *entry;
    s32 id;
    void *stack;
    u8 pad1C4[4];
} S_thr;

typedef struct {
    S_thr thr[2];
    S_thr *volatile cur;
} S_8010b328;

extern void func_80006d60(void *, s32, void *, void *, void *, s32);
extern s32 func_80007010(void *);
extern s32 func_800072e0(void);
extern void func_80007300(s32);
extern void func_8000c9e0(void *, void *, s32);
extern void func_8000db90(void *);
extern S_8010b328 D_8010b328;
extern s32 D_80112bf0;
extern s32 D_80139b30;

void func_8004ca84(void) {
    s32 msg;
    s32 i = 0;

    while (1) {
        if (i >= 2) {
            break;
        }
        D_8010b328.cur = &D_8010b328.thr[i];
        switch (D_8010b328.cur->f0) {
        case 2: {
            s32 mask = func_800072e0();
            S_thr *t0 = D_8010b328.cur;
            S_thr *t1 = D_8010b328.cur;
            S_thr *t2 = D_8010b328.cur;
            s32 pri = func_80007010(&D_80112bf0) + 1;
            s32 id = t0->id;
            void *entry = t1->entry;
            void *stack = t2->stack;
            func_80006d60(D_8010b328.cur->thread, id, entry, NULL, stack, pri);
            func_80007300(mask);
        }
        case 4:
            D_8010b328.cur->f0 = 0x7F;
            func_8000db90(D_8010b328.cur->thread);
            func_8000c9e0(&D_80139b30, &msg, 1);
            break;
        case 1:
            if (--D_8010b328.cur->f2 <= 0) {
                D_8010b328.cur->f0 = 0x7F;
                func_8000db90(D_8010b328.cur->thread);
                func_8000c9e0(&D_80139b30, &msg, 1);
            }
            break;
        }
        i++;
    }
}
