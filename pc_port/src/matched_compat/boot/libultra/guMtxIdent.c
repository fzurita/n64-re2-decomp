/* Minimal PC compat copy of boot/libultra/guMtxIdent.c:
 * avoids static-inline redeclaration clash with PR/gu.h extern guMtxIdentF/guMtxF2L. */
#include "mbi.h"
#include "gu.h"

void guMtxIdent(Mtx *m) {
    float mf[4][4];
    guMtxIdentF(mf);
    guMtxF2L(mf, m);
}
