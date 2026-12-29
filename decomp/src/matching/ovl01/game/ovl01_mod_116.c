/* @rodata_f32 0x3f800000=D_800b8860 0x3e800000=D_800b8864 0x43c00000=D_800b8868 0x43000000=D_800b886c 0x42e52ee0=D_800b8870 */
/* @rodata_f64 0x4080000000000000=D_800b8850 0x4090000000000000=D_800b8858 */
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

extern void func_80009470(void *, void *, f32, f32, f32, f32, f32);
extern f32 func_80047d70(f32, f32);
extern f32 D_800efc44;
extern f32 D_800efc48;
extern f32 D_800efc4c;
extern u16 D_800efc50;
extern u16 D_800efc52;
extern f32 D_800efc54;
extern f32 D_800efc58;
typedef struct {
    u8 pad0[0x98]; s32 f98; u8 pad9C[0x14]; u8 fB0[0x100];
    f32 f1B0; f32 f1B4; f32 f1B8; f32 f1BC; u8 f1C0[0x10];
} S_80131550;
extern S_80131550 D_80131550;
void func_800428e0(s32 arg0) {
    S_80131550 *s = &D_80131550;
    s32 v = arg0 << 7;
    f64 d = (f64)v;
    f32 fov;
    s->f98 = v;
    D_800efc50 = arg0;
    D_800efc54 = (f32)((d + 512.0) / (512.0 - d));
    D_800efc52 = (arg0 * 240) / 224;
    D_800efc58 = (f32)((d * 1024.0) / (512.0 - d));
    fov = func_80047d70(D_800efc4c / (f32)arg0, 1.0f);
    s->f1B8 = (f32)s->f98 * 0.25f;
    s->f1BC = D_800efc48 / 384.0f;
    s->f1B4 = 128.0f;
    s->f1B0 = fov * 114.59155f;
    func_80009470(s->fB0, s->f1C0, s->f1B0, s->f1BC, s->f1B4, s->f1B8, D_800efc44);
}