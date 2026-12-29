typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern s32 func_8009202c(void);
extern void func_80097fd0(void);
extern u8 D_8012bf99;
extern void (*D_8012fa2c[])(void);

s32 func_80092650(void) {
    D_8012fa2c[D_8012bf99]();
    func_80097fd0();
    return func_8009202c();
}
