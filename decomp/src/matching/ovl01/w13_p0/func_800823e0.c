typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern u32 D_801137f0;
extern u32 D_801137f4;
extern s32 *D_8010b6e8;
extern s32 *D_8010b6ec;

void func_800823e0(void) {
    s32 *p;
    u32 n;

    p = D_8010b6e8;
    n = (D_801137f0 * D_801137f4) >> 1;
    while (n--) {
        *p++ = 0;
    }
    if (D_8010b6ec != 0) {
        p = D_8010b6ec;
        n = (D_801137f0 * D_801137f4) >> 1;
        while (n--) {
            *p++ = 0;
        }
    }
}
