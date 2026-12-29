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

extern u8 *ovl04_D_80180770;
void ovl04_8017f190(u8 *arg0) {
    u32 i;
    u8 *base;
    u8 *ent;

    for (i = 0; i < 0xFU; i++) {
        arg0[i] = 0xF;
    }
    for (i = 0; i < 0xFU; i++) {
        s32 y;
        base = ovl04_D_80180770;
        if (i >= base[0x176]) {
            break;
        }
        ent = base + i * 0x16;
        y = ent[0x3E];
        y -= 0x1A;
        arg0[(y * 10 + ent[0x3F]) - 0x1A] = i;
    }
}
