typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
extern void func_8006d5dc(void *, s32);
typedef struct {
    u8 f0; u8 f1; u8 f2; u8 pad3[0x155];
    s32 f158[6]; u8 pad170[4];
} Slot_174;
typedef struct {
    Slot_174 slots[14]; u8 pad[0xC]; u8 f1464;
} S_80113ad0;
extern S_80113ad0 D_80113ad0;
void func_8006d628(u32 arg0, s32 arg1) {
    S_80113ad0 *g = &D_80113ad0;
    Slot_174 *p;
    s32 *q;
    s32 i;
    if (g->f1464 == 0) {
        if (arg0 >= 10) {
            arg0 = 2;
            while (g->slots[arg0].f1 != 0 && arg0 != 9) {
                arg0++;
                if (arg0 >= 10) return;
            }
        }
    } else {
        if (arg0 >= 14) {
            arg0 = 10;
            while (g->slots[arg0].f1 != 0 && arg0 != 13) {
                arg0++;
                if (arg0 >= 14) return;
            }
        }
    }
    p = &g->slots[arg0];
    p->f2 = 0;
    q = p->f158;
    i = 6;
    do {
        *q++ = 0;
    } while (--i != 0);
    if (((u32)arg1 << 1) & 1U) { g->slots[0].f158[0] = i; func_8006d5dc(q, arg1); } else { func_8006d5dc(p, arg1); }
}