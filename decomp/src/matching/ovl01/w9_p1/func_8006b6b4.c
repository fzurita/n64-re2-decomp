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
    u8 raw[0x40];
} Task64;

extern void func_80006f50(s32);
extern s32 func_800072e0(void);
extern void func_80007300(s32);
extern void func_8000d460(void *);
extern void func_8000d66c(void *);
extern void func_8000f020(void);
extern void func_8006b3dc(s32, s32, s32);
extern void *D_80112778;
extern u8 D_8011277c;
extern u8 D_8011277d;
extern u8 D_8011277e;
extern Task64 D_80112868[];
extern u8 D_80112968[5];
extern void *D_80112a20;

void func_8006b6b4(void) {
    s32 mask = func_800072e0();

    if (D_8011277e == 5) {
        func_80007300(mask);
        return;
    }
    {
        u8 s3;
        u8 a0 = 10;
        if (D_80112968[4] == 4) {
            a0 = 4;
        }
        if (D_8011277c == 4) {
            s3 = 11;
        } else if (D_80112968[3] == 4) {
            s3 = 3;
        } else if (D_80112968[0] == 4) {
            s3 = 0;
        } else if (D_80112968[1] == 4) {
            s3 = 1;
        } else if (D_80112968[2] == 4) {
            s3 = 2;
        } else {
            s3 = 10;
        }
        if (D_80112968[D_8011277d] == 4) {
            s3 = D_8011277d;
        }
        if (D_8011277e != 10) {
            func_80007300(mask);
            return;
        }
        {
            s32 id = s3;
            if (id == 11) {
                func_8000d460(D_80112778);
                func_8000d66c(D_80112778);
                D_8011277c = 6;
                D_8011277e = id;
            } else if (a0 != 10) {
                D_80112968[4] = 6;
                D_8011277e = 4;
                func_8000f020();
                func_8000d460(D_80112a20);
                func_8000d66c(D_80112a20);
                func_8006b3dc(a0, 1, 1);
            } else if (s3 != 10 && (D_8011277d == 10 || s3 == D_8011277d)) {
                Task64 *t;
                D_80112968[id] = 6;
                D_8011277e = id;
                func_8000f020();
                t = &D_80112868[id];
                func_8000d460(t);
                func_8000d66c(t);
                func_8006b3dc(id, 3, 1);
                D_8011277d = s3;
                func_80006f50(960);
            }
        }
    }
    func_80007300(mask);
}
