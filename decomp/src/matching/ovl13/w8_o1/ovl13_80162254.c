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
    u8 pad0[0x19A7A];
    u16 f19A7A;
    u8 pad1[0x19C72 - 0x19A7C];
    s16 f19C72;
} S_c76b0;

extern void ovl13_80165c68();
extern S_c76b0 D_800c76b0;

void ovl13_80162254(void *arg0) {
    s32 var_a1;
    u16 temp_v0;
    u32 temp_a2;

    var_a1 = 0;
    if ((D_800c76b0.f19C72 >= 0) || (*(s8 *)((s8 *)arg0 + 0x2BD) > 0) || (*(u32 *)((s8 *)arg0 + 0x28C) >= 0x708U)) {
        temp_a2 = *(u32 *)((s8 *)arg0 + 0x28C);
        if (temp_a2 < 0x709U) {
            var_a1 = 1;
        }
        if ((D_800c76b0.f19A7A & 4) && (temp_a2 < 0x1519U)) {
            var_a1 = 1;
        }
        if (D_800c76b0.f19A7A & 1) {
            var_a1 = 1;
        }
        if (*(u16 *)((s8 *)arg0 + 0x2C6) & 1) {
            temp_v0 = *(u16 *)((s8 *)arg0 + 0x1F4) - 1;
            *(u16 *)((s8 *)arg0 + 0x1F4) = temp_v0;
            if ((s16)temp_v0 == -1) {
                var_a1 = 1;
            }
        }
        if (var_a1 != 0) {
            ovl13_80165c68(arg0, 1);
        }
    }
}
