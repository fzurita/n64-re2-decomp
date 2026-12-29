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
    u8 pad[0x19A7A];
    u16 f19A7A;
} S_800c76b0;

extern void ovl13_80162340();
extern void ovl13_80165c58();
extern S_800c76b0 D_800c76b0;
void ovl13_8016519c(void *arg0) {
    ovl13_80162340();
    switch ((*(u8 *)((s8 *)(arg0) + (7)))) {
    case 0:
        (*(u16 *)((s8 *)(arg0) + (0x2C6))) |= 0x20;
        (*(u8 *)((s8 *)(arg0) + (7)))++;
    case 1:
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) {
            (*(u16 *)((s8 *)(arg0) + (0x270))) = 0U;
            ovl13_80165c58(arg0, 1, 1);
        }
        break;
    case 2:
        (*(u16 *)((s8 *)(arg0) + (0x2C6))) &= 0xFFDF;
        (*(u8 *)((s8 *)(arg0) + (7)))++;
    case 3:
        if (((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) || (D_800c76b0.f19A7A & 1)) {
            (*(u16 *)((s8 *)(arg0) + (0x270))) = 0U;
            ovl13_80165c58(arg0, 1, 1);
        }
        break;
    }
}
