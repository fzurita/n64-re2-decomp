typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad00[0x19C2A];
    u16 f19C2A;
} GState;

extern GState D_800c76b0;

void ovl14_80162e10(u32 *arg0, s32 arg1) {
    switch (arg1) {
    case 0:
        *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x10000000U;
        break;
    case 1:
        *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x18000000U;
        break;
    case 2:
        *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x08000000U;
        break;
    case 3:
        *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x0C000000U;
        break;
    case 4:
        if (D_800c76b0.f19C2A == 7 || D_800c76b0.f19C2A == 8) {
            *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x0C000000U;
        } else {
            *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x04000000U;
        }
        break;
    case 5:
        *arg0 &= 0xE3FFFFFFU;
        break;
    }
}
