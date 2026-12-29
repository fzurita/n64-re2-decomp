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
    u8 pad[0x1A40];
    u8 f1a40;
} S52f40;

extern void func_80027650(s32);
extern void func_8004cd88(s32);
extern void func_8004cdd4(void);
extern void func_8004ce90(s32);
extern void func_8004cec4(s32);
extern void func_800540f0(void);
extern void func_8005497c(void);
extern S52f40 D_800df6b0;
extern u8 D_800e9182;
extern s32 D_8010bfa8;

void func_80052f40(void) {
    func_8004ce90(0);
    func_80027650(0);
    D_8010bfa8 = (D_8010bfa8 << 1) | 1;
    while (1) {
        switch (D_800df6b0.f1a40 & 3) {
        case 0:
            func_800540f0();
            break;
        case 1:
            func_8005497c();
            break;
        default:
            goto done;
        }
        func_8004cd88(1);
    }
done:
    D_8010bfa8 <<= 1;
    func_8004cec4(0);
    D_800e9182 = 2;
    func_8004cdd4();
}
