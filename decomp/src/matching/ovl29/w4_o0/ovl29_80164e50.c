typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef struct { s16 a; s16 b; } Pos16;
extern Pos16 ovl29_D_80169894[];
void ovl29_80164e50(void *arg0) {
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x10) {
        Pos16 *tbl = ovl29_D_80169894;
        Pos16 *p;
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        p = &tbl[(*(u16 *)((s8 *)(arg0) + (0x270))) & 0xF];
        (*(s32 *)((s8 *)(arg0) + (0x28))) = p->a;
        (*(s32 *)((s8 *)(arg0) + (0x30))) = p->b;
    }
}
