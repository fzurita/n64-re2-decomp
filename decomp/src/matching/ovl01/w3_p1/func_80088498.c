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

typedef struct S88498Block {
    u16 flags;
    u16 pad;
    s32 size;
} S88498Block;

extern S88498Block *D_8012bae0;

void func_80088498(S88498Block *arg0) {
    S88498Block *cur;
    S88498Block *prev;
    S88498Block *next;

    cur = D_8012bae0;
    prev = NULL;
    while (!(cur->flags & 8)) {
        next = (S88498Block *)((u8 *)cur + cur->size + 0x10);
        if ((cur->flags & 2) && (arg0 == cur)) {
            cur->flags = 1;
            if (next->flags & 1) {
                cur->size += next->size + 0x10;
            }
            if ((prev != NULL) && (prev->flags & 1)) {
                prev->size += cur->size + 0x10;
            }
            break;
        }
        prev = cur;
        cur = next;
    }
}
