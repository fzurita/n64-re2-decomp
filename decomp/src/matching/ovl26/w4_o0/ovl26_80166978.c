typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef struct {
    u8 pad0[8];
    u8 f08[0x50];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[0x11A];
} Part;
extern s32 func_80040e58();
void ovl26_80166978(void *arg0) {
    s32 temp_s1, temp_s2;
    Part *parts, *p;
    if ((*(u8 *)((s8 *)(arg0) + (0x2B8))) != 0) {
        parts = *(Part **)((s8 *)(arg0) + (0x234));
        temp_s1 = *(u16 *)((s8 *)(arg0) + (0x2BA));
        temp_s2 = -temp_s1;
        parts[11].f5C = temp_s2;
        func_80040e58(&parts[11].f58, parts[11].f08);
        p = &parts[12];
        p->f5A = temp_s1;
        temp_s1 *= 2;
        p->f5C = temp_s1;
        func_80040e58(&p->f58, p->f08);
        p = &parts[13];
        p->f5A = temp_s2;
        p->f5C = temp_s1;
        func_80040e58(&p->f58, p->f08);
    }
}
