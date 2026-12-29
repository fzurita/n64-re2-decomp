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
    u8 pad0[8];
    s32 unk8;
    u8 padC[4];
} S_Elem;

typedef struct {
    u8 pad0[8];
    s32 unk8;
    u8 padC[0x18];
    S_Elem arr[128];
} S_80124858;

extern s32 D_80124830;
extern s32 D_80124834;
extern s32 D_8012483c;
extern S_80124858 D_80124858;
void func_800856a4(void) {
    S_Elem *var_a2;
    s32 var_a1;

    D_8012483c = 2;
    D_80124858.unk8 = 0;
    var_a2 = D_80124858.arr;
    var_a1 = 0x7F;
    do {
        var_a2->unk8 = 0;
        var_a1 -= 1;
        var_a2 += 1;
    } while (var_a1 != -1);
    D_80124830 = 0;
    D_80124834 = -1;
}
