extern void *memcpy(void *, const void *, unsigned int);

void *proutSprintf(void *dst, const char *buf, unsigned int n) {
    return (char *)memcpy(dst, buf, n) + n;
}
