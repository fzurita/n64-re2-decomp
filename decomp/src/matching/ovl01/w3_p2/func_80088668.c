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
    u8 pad1[0xB];
    void *fC;
} S_8012bcb0;

extern void func_80006d30(void *, void *, s32);
extern void func_8000c9e0(void *, s32, s32);
extern void func_8000cb60(void *, s32, s32);
extern u8 func_800885c0(void);
extern S_8012bcb0 D_8012bcb0;
extern s32 D_8012bcf8;
extern s32 D_8012bd10;
extern s32 D_8012bd30;
extern s32 D_8012bd48;

void func_80088668(void) {
    func_80006d30(&D_8012bcf8, &D_8012bd10, 8);
    func_80006d30(&D_8012bd30, &D_8012bd48, 0xA);
    D_8012bcb0.f0 = 0;
    while (1) {
        func_8000c9e0(&D_8012bd30, 0, 1);
        if (D_8012bcb0.f0 != 0) {
            if (!func_800885c0()) {
                D_8012bcb0.f0 = 0;
                func_8000cb60(D_8012bcb0.fC, 0, 1);
            }
        } else {
            func_8000cb60(&D_8012bcf8, 0, 1);
        }
    }
}
