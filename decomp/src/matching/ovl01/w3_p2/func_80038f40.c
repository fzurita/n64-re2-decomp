typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32; typedef int s32;
typedef struct { u8 f0; u8 f1; u8 pad2[0x16]; s16 f18; u8 pad1A[3]; u8 f1D; u8 pad1E[0x5E]; } Elem;
extern Elem D_800eebac;
s32 func_80038f40(s32 arg0) {
    Elem *end = &D_800eebac;
    Elem *p = end - 96;
    do {
        p++;
        if (p->f1D == arg0) {
            p->f1 = 0;
            p->f0 = 0;
            p->f18 = 0;
        }
    } while (p != end);
    return 0;
}
