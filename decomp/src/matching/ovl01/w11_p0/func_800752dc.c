typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u16 f0;
    u16 f2;
} Pair4;

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void func_8004cd88(s32);
extern void func_800a86a0(s32, u16, s32, s32, s32);
extern void func_800a8a04(void);
extern s32 D_8011a700;
extern s32 D_8011a704;
extern s32 D_8011a708;
extern s32 D_8011a70c;
extern Pair4 D_8013a140[];
extern u16 D_8013a168;

u16 func_800752dc(u16 arg0, u16 arg1, u16 arg2) {
    Pair4 stack[10];
    s32 saved = 0;

    if (arg1 < 4) {
        u16 count = 0;
        while (D_8013a168 != 0) {
            u16 id;
            if (D_8013a140[D_8013a168 - 1].f2 < 4) {
                break;
            }
            D_8013a168--;
            stack[count].f0 = D_8013a140[D_8013a168].f0;
            id = D_8013a140[D_8013a168].f2;
            stack[count].f2 = id;
            if (id < 4 && saved == 0) {
                if (arg2 != 0) {
                    func_8004cd88(1);
                }
                saved = os_disable_interrupts();
            }
            count++;
            func_800a8a04();
        }
        D_8013a140[D_8013a168].f0 = arg0;
        D_8013a140[D_8013a168].f2 = arg1;
        D_8013a168++;
        func_800a86a0(D_8011a700, arg0, D_8011a704, D_8011a708, D_8011a70c);
        while (count != 0) {
            Pair4 *src;
            Pair4 *dst;
            u16 id;
            count--;
            {
                u16 tmp;
                src = &stack[count];
                tmp = src->f0;
                dst = &D_8013a140[D_8013a168];
                dst->f0 = tmp;
                arg0 = tmp;
            }
            id = src->f2;
            D_8013a168++;
            dst->f2 = id;
            if (id >= 4) {
                if (saved != 0) {
                    os_enable_interrupts(saved);
                    saved = 0;
                    if (arg2 != 0) {
                        func_8004cd88(1);
                    }
                }
            }
            func_800a86a0(D_8011a700, arg0, D_8011a704, D_8011a708, D_8011a70c);
        }
        if (saved != 0) {
            os_enable_interrupts(saved);
            if (arg2 != 0) {
                func_8004cd88(1);
            }
        }
    } else if (D_8013a168 < 10) {
        D_8013a140[D_8013a168].f0 = arg0;
        D_8013a140[D_8013a168].f2 = arg1;
        D_8013a168++;
        func_800a86a0(D_8011a700, arg0, D_8011a704, D_8011a708, D_8011a70c);
        return D_8013a168;
    } else {
        return 0;
    }
}
