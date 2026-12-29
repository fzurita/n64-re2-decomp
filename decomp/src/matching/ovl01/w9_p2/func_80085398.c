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

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
} Node16;

typedef struct {
    u32 f0;
    u32 head;
    u32 f8;
    u32 fC;
    s32 count;
    u32 bits[4];
    Node16 nodes[128];
} S_80124858;

extern S_80124858 D_80124858;

void func_80085398(u32 arg0, u32 arg1) {
    S_80124858 *g = &D_80124858;
    Node16 *p = g->nodes;
    Node16 *first = NULL;
    s32 head = -1;
    s32 i = 0;

    do {
        if (g->bits[i >> 5] & (1 << (i & 31))) {
            u32 v = p->f4;
            if (v >= arg0 && v < arg1) {
                p->f4 = head;
                head = i;
                p->f0 |= 0xFF;
                g->bits[i >> 5] &= ~(1 << (i & 31));
                if (first == NULL) {
                    first = p;
                }
                D_80124858.count--;
            }
        }
        i++;
        p++;
    } while (i < 128);
    if (head >= 0) {
        s32 irq = os_disable_interrupts();
        first->f4 = g->head;
        g->head = head;
        os_enable_interrupts(irq);
    }
}
