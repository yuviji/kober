typedef unsigned long size_t;
void *memchr(const void *, int, size_t);
size_t strnlen(const char *s, size_t n)
{
  const char *p = memchr(s, 0, n);
  return (p) ? (p - s) : (n);
}

