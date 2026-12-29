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
    u8 pad0[0x1AA];
    union {
        u16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } f1aa;
    u8 pad1[0x10C];
    u16 f2b8;
} Arg7efe8;

extern void func_800807cc(void);
extern u16 func_80080af4(Arg7efe8 *, s32);
extern u8 D_8011af7f;
extern void (*D_8011b2ac[])(Arg7efe8 *, s32, s32);
extern u8 D_8011b2d8[];

void func_8007efe8(Arg7efe8 *arg0, s32 arg1, s32 arg2) {
    func_800807cc();
    if (D_8011af7f == 0) {
        u8 prev = arg0->f1aa.b.lo & 0xF;
        arg0->f1aa.h &= 0xFF00;
        arg0->f1aa.h |= func_80080af4(arg0, 0xBB8);
        arg0->f2b8 &= 0x7FFF;
        if (prev != (arg0->f1aa.h & 0xF)) {
            arg0->f2b8 &= ~3;
            arg0->f2b8 = (arg0->f2b8 | D_8011b2d8[arg0->f1aa.h & 0xF]) | 0x8000;
        }
        D_8011af7f = 0xF;
    } else {
        D_8011af7f--;
    }
    D_8011b2ac[arg0->f1aa.h & 0xF](arg0, arg1, arg2);
}
