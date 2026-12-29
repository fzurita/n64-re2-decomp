typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef struct {
    u8 pad0[0x19C72];
    s16 f19C72;
    u8 pad1[0xA];
    s16 f19C7E;
    u8 pad2[0xB4];
    u16 f19D34;
} S_800c76b0;
extern S_800c76b0 D_800c76b0;
s32 func_8008c3a0(void) {
    u32 hp = D_800c76b0.f19C72;
    u32 max_hp = D_800c76b0.f19C7E;
    if (D_800c76b0.f19D34 != 0) {
        return 4;
    }
    if ((max_hp >> 1) < hp) {
        return 0;
    }
    if (hp >= 41U) {
        return 1;
    }
    if (hp >= 21U) {
        return 2;
    }
    return 3;
}
