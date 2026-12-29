typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    volatile u16 unk0;
    u8 pad[0x1C6];
} S_1C8;
extern S_1C8 D_8010b328[];
void func_8004cec4(s32 arg0) {
    D_8010b328[arg0].unk0 &= ~0x40;
}
