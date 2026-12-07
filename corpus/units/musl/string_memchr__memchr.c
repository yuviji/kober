typedef unsigned long size_t;
typedef unsigned long uintptr_t;
void *memchr(const void *src, int c, size_t n)
{
  const unsigned char *s = src;
  c = (unsigned char) c;
  for (; ((((uintptr_t) s) & ((sizeof(size_t)) - 1)) && n) && ((*s) != c); s++, n--)
    ;

  if (n && ((*s) != c))
  {
    typedef size_t word;
    const word *w;
    size_t k = (((size_t) (-1)) / 255) * c;
    for (w = (const void *) s; (n >= (sizeof(size_t))) && (!(((((*w) ^ k) - (((size_t) (-1)) / 255)) & (~((*w) ^ k))) & ((((size_t) (-1)) / 255) * ((255 / 2) + 1)))); w++, n -= sizeof(size_t))
      ;

    s = (const void *) w;
  }
  for (; n && ((*s) != c); s++, n--)
    ;

  return (n) ? ((void *) s) : (0);
}

