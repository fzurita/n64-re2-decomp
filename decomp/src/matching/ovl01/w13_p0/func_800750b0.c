typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern void func_800b2098(s32, s32, s32, s32);
extern u8 D_80119e73;
extern u8 D_80119e74;
extern u16 D_80119e7c;
extern u8 D_8011a28f;

void func_800750b0(u16 arg0) {
    if (arg0 != 0) {
        D_8011a28f = D_80119e73;
    }
    func_800b2098(((s32)(D_80119e73 * D_80119e7c) >> 7) & 0xFF, 0, 0, 1);
    func_800b2098(((s32)(D_80119e74 * D_80119e7c) >> 7) & 0xFF, 0, 1, 0);
}
