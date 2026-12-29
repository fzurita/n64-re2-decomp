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
    u8 pad[0x10];
    s16 f12;
} Entry;

extern s32 func_80033604(void);
extern void func_80037780();
extern Entry ovl23_D_801662e0[];
void ovl23_80162140(void *arg0) {
    s16 sp10[3];
    Entry *p;
    u8 *temp_s1;
    u32 i;

    i = 0;
    p = ovl23_D_801662e0;
    for (; i < 15; i++, p++) {
        temp_s1 = (*(u8 **)((s8 *)(arg0) + (0x234))) + p->f0 * 0x178;
        if (p->f12 != 0) {
            sp10[2] = 0;
            sp10[1] = 0;
            sp10[0] = 0;
            func_80037780(0x040E2000, (func_80033604() & 0xFF) * 0x10, temp_s1 + 0x38, sp10);
        }
    }
}
