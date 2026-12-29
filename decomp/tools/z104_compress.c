#include <stdio.h>
#include <stdlib.h>
#include "zlib.h"

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <in.bin> <out.zlib>\n", argv[0]);
        return 1;
    }
    FILE *fi = fopen(argv[1], "rb");
    if (!fi) { perror(argv[1]); return 2; }
    fseek(fi, 0, SEEK_END);
    long slen = ftell(fi);
    fseek(fi, 0, SEEK_SET);
    unsigned char *src = (unsigned char *)malloc((size_t)(slen > 0 ? slen : 1));
    if (!src) return 3;
    if (slen > 0 && fread(src, 1, (size_t)slen, fi) != (size_t)slen) {
        fclose(fi); free(src); return 4;
    }
    fclose(fi);

    unsigned long dlen = (unsigned long)slen + 65536UL;
    unsigned char *dst = (unsigned char *)malloc(dlen);
    if (!dst) { free(src); return 5; }

    z_stream s;
    s.zalloc = Z_NULL;
    s.zfree = Z_NULL;
    s.opaque = Z_NULL;
    if (deflateInit2(&s, 9, Z_DEFLATED, 14, 8, Z_DEFAULT_STRATEGY) != Z_OK) {
        free(src); free(dst); return 6;
    }
    s.next_in = src;
    s.avail_in = (uInt)slen;
    s.next_out = dst;
    s.avail_out = (uInt)dlen;
    int rc = deflate(&s, Z_FINISH);
    if (rc != Z_STREAM_END) {
        deflateEnd(&s); free(src); free(dst); return 7;
    }
    unsigned long out_len = s.total_out;
    deflateEnd(&s);

    FILE *fo = fopen(argv[2], "wb");
    if (!fo) { perror(argv[2]); free(src); free(dst); return 8; }
    if (fwrite(dst, 1, out_len, fo) != out_len) {
        fclose(fo); free(src); free(dst); return 9;
    }
    fclose(fo);
    free(src);
    free(dst);
    return 0;
}
