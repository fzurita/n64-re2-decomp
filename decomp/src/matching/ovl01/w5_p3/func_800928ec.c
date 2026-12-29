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
    u8 pad[0x21818];
    struct {
        u8 pad0[2];
        u8 f2;
        u8 pad1;
    } arr[256];
} S928ecG;

typedef struct {
    u8 pad0[1];
    u8 f1;
    u8 pad1[10];
    u8 fc;
    u8 pad2[9];
    u8 f16;
} S928ecBF98;

extern void func_80043620(void);
extern void func_80093ddc(void);
extern void func_80095c34(void);
extern void func_800962fc(u8);
extern void func_80096d90(void);
extern void func_800978a4(void);
extern void func_80097c4c(void);
extern S928ecG D_800c76b0;
extern S928ecBF98 D_8012bf98;
extern void (*D_8012fa90[])(void);

void func_800928ec(void) {
    S928ecG *g = &D_800c76b0;
    D_8012bf98.f16 = 1;
    func_80043620();
    func_80096d90();
    func_800978a4();
    func_80097c4c();
    D_8012fa90[D_8012bf98.f1]();
    func_80093ddc();
    func_80095c34();
    func_800962fc(g->arr[D_8012bf98.fc].f2);
}
