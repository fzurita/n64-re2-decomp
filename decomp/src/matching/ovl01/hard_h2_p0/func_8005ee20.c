typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x19AE6];
    s16 f19AE6;
} S_800c76b0;

typedef struct {
    u8 pad0[0x1E9];
    u8 f1E9;
    u8 pad1EA[0x4A];
    u8 *f234;
} S_arg0;

typedef struct {
    s16 x, y, z;
} SVec3;

extern void func_80037780(s32, s32, void *, void *);
extern void func_8005d700(S_arg0 *);
extern void func_80077adc(s32, void *);
extern S_800c76b0 D_800c76b0;
extern u8 D_80131781;

void func_8005ee20(S_arg0 *arg0) {
    SVec3 sp10;
    s32 a1;

    if ((u8)(arg0->f1E9 % 3U) == 1) {
        u8 *a2 = arg0->f234 + 0x1060;
        a1 = D_800c76b0.f19AE6;
        sp10.x = 0x96;
        sp10.y = 0x4B0;
        sp10.z = 0;
        func_80037780(0x031D1200, a1, a2, &sp10);
        D_80131781 = 1;
    }
    if (arg0->f1E9 == 1) {
        a1 = (s32)arg0->f234;
        func_80077adc(0x01000001, (u8 *)a1 + 0x1044);
        func_8005d700(arg0);
    }
    if (arg0->f1E9 == 0xB) {
        func_80077adc(0x010B0001, arg0->f234 + 0x1044);
    }
}
