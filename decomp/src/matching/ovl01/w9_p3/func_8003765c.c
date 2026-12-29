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
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S_elem;

extern s16 func_800844cc(s32);
extern u32 func_800844e4(u32);
extern u8 D_800ebb98[16];
extern u8 *D_800ebba8[];

void func_8003765c(void) {
    u32 i;

    for (i = 0; i < 16; i++) {
        u8 *ptr;
        u32 min_val;
        S_elem *e;
        u8 *q;
        u32 cnt;

        if (i >= 8 && D_800ebb98[i] == 0xFF) {
            break;
        }
        ptr = D_800ebba8[D_800ebb98[i]];
        min_val = 0x7FFFFFFF;
        e = (S_elem *)(ptr + (func_800844cc(*(s16 *)ptr) * 8 + 8));
        cnt = func_800844e4(*(u32 *)ptr) >> 16;
        do {
            cnt--;
            if (e->f1 < min_val) {
                min_val = e->f1;
            }
            e++;
        } while (cnt != 0);
        e = (S_elem *)(ptr + (func_800844cc(*(s16 *)ptr) * 8 + 8));
        cnt = func_800844e4(*(u32 *)ptr) >> 16;
        q = &e->f1;
        do {
            cnt--;
            *q -= min_val;
            q += 4;
        } while (cnt != 0);
    }
}
