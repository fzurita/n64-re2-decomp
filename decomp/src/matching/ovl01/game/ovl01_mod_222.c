/* Merged Pure-C TU: ovl01/game/ovl01_mod_229 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 f0;
    u8 pad1[0xB];
    void *fC;
} S_8012bcb0;
typedef struct {
    u8 f0;
    u8 pad1;
    s16 f2;
    s16 f4;
    u16 pad6;
    s32 f8;
    s32 fc;
} Unk88724;

extern s32 D_8012bcf8;
extern s32 D_8012bd10;
extern s32 D_8012bd30;
extern s32 D_8012bd48;
extern s32 D_8012baf0;
extern s32 D_8012baf4;
extern s32 D_8012baf8;
extern s32 D_8012bafc;

extern void func_80006d30(void *, void *, s32);
extern void func_8000cb60(void *, s32, s32);
extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void func_80007320(s32, s32);
extern s32 func_8000bd80(void *, s32, s32, s32, s32, s32, void *);
extern void func_8000efa0(s32, s32);
extern void func_80011390(void);

void func_80088668(void) {
    extern void func_8000c9e0(void *, s32, s32);
    extern u8 func_800885c0(void);
    extern S_8012bcb0 D_8012bcb0;

    func_80006d30(&D_8012bcf8, &D_8012bd10, 8);
    func_80006d30(&D_8012bd30, &D_8012bd48, 0xA);
    D_8012bcb0.f0 = 0;
    while (1) {
        func_8000c9e0(&D_8012bd30, 0, 1);
        if (D_8012bcb0.f0 != 0) {
            if (!func_800885c0()) {
                D_8012bcb0.f0 = 0;
                func_8000cb60(D_8012bcb0.fC, 0, 1);
            }
        } else {
            func_8000cb60(&D_8012bcf8, 0, 1);
        }
    }
}

s32 func_80088724(s32 arg0, s32 arg1, s32 arg2) {
    extern void func_800885c0(void);
    extern Unk88724 D_8012bcb0;

    if (arg1 != 0) {
        D_8012bcb0.f8 = arg0;
        D_8012bcb0.f2 = arg1;
        D_8012bcb0.fc = arg2;
        D_8012bcb0.f4 = 0;
        D_8012bcb0.f0 = 1;
        func_800885c0();
    }
    return 1;
}

void func_80088764(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_8000c9e0(void *, s32, s32);

    s32 sp20[6];
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v0;
    s32 var_s1;
    u32 var_s0;

    temp_v0 = os_disable_interrupts();
    temp_a1 = D_8012baf8 + 1;
    D_8012baf8 = temp_a1;
    if (D_8012bafc < temp_a1) {
        D_8012bafc = temp_a1;
    }
    os_enable_interrupts(temp_v0);
    func_8000efa0(arg0, arg2);
    var_s1 = 0;
    if (D_8012baf0 != 0) {
        do {
            var_s0 = arg2 - var_s1;
            if ((u32) D_8012baf4 < var_s0) {
                var_s0 = (u32) D_8012baf4;
            }
            func_8000bd80(sp20, 0, 0, arg1 + var_s1, arg0 + var_s1, (s32) var_s0, &D_8012bd30);
            func_8000c9e0(&D_8012bcf8, 0, 1);
            var_s1 += var_s0;
        } while (var_s1 != arg2);
    } else {
        func_8000bd80(sp20, 0, 0, arg1, arg0, arg2, &D_8012bd30);
        func_8000c9e0(&D_8012bcf8, 0, 1);
    }
    func_80007320(arg0, arg2);
    func_80011390();
    temp_a0 = os_disable_interrupts();
    D_8012baf8 -= 1;
    os_enable_interrupts(temp_a0);
}
