typedef unsigned long size_t;
void *malloc(size_t);
void *memcpy(void * restrict, const void * restrict, size_t);
size_t strnlen(const char *, size_t);
char *strndup(const char *s, size_t n)
{
  size_t l = strnlen(s, n);
  char *d = malloc(l + 1);
  if (!d)
    return (void *) 0;
  memcpy(d, s, l);
  d[l] = 0;
  return d;
}

