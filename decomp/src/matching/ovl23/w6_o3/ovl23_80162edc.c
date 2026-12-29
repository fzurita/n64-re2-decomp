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
    u8 pad[6];
    s16 f6;
    s32 f8;
} Entry;

extern s32 func_800385a4();
extern Entry ovl23_D_8016652c[];
void ovl23_80162edc(void *arg0) {
    u32 i;
    s32 base = (*(s32 *)((s8 *)(arg0) + (0x234)));

    for (i = 0; i < 14; i++) {
        func_800385a4(
            ovl23_D_8016652c[i].f6 | 0x05030000,
            ((*(s16 *)((s8 *)(arg0) + (0x66))) << 0x10) | (i + 0x90),
            base + (ovl23_D_8016652c[i].f8 * 0x178) + 0x38,
            &ovl23_D_8016652c[i]
        );
    }
}
