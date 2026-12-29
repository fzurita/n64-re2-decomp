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

extern s32 ovl02_8017bbe8();
extern s32 ovl02_8017bec8();
extern s32 ovl02_D_80185744;
extern s32 ovl02_D_80185748;
extern s32 ovl02_D_8018575c;
extern s32 ovl02_D_80185788;
extern s32 ovl02_D_80186c94;
void ovl02_8017d744(void) {
    s32 temp_s0;
    s32 temp_s1;
    void *temp_v1;

    temp_v1 = *(void **)((s32)&ovl02_D_80186c94);
    (*(s32 *)((s8 *)(temp_v1) + (0x41C))) = 1;
    (*(s32 *)((s8 *)(temp_v1) + (0x420))) = 0;
    ovl02_8017bec8(8);
    *(s32 *)((s32)&ovl02_D_80185788) = ovl02_8017bec8(1);
    *(s32 *)((s32)&ovl02_D_8018575c) = ovl02_8017bec8(2);
    temp_s0 = ovl02_8017bec8(2);
    temp_s1 = ovl02_8017bec8(2);
    ovl02_8017bec8(0xC);
    ovl02_8017bbe8(1);
    ovl02_8017bec8(8);
    ovl02_8017bec8(1);
    ovl02_8017bec8(2);
    ovl02_8017bec8(5);
    *(s32 *)((s32)&ovl02_D_80185744) = (temp_s0 << 0xC) | (*(s32 *)((s32)&ovl02_D_80185744) & 0xFFF);
    *(s32 *)((s32)&ovl02_D_80185748) = (temp_s1 << 0xC) | (*(s32 *)((s32)&ovl02_D_80185748) & 0xFFF);
}
