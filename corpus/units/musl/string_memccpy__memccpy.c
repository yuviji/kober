typedef unsigned long size_t;
typedef unsigned long uintptr_t;
void *memccpy(void * restrict dest, const void * restrict src, int c, size_t n)
{
  unsigned char *d = dest;
  const unsigned char *s = src;
  c = (unsigned char) c;
  typedef size_t word;
  word *wd;
  const word *ws;
  if ((((uintptr_t) s) & ((sizeof(size_t)) - 1)) == (((uintptr_t) d) & ((sizeof(size_t)) - 1)))
  {
    for (; ((((uintptr_t) s) & ((sizeof(size_t)) - 1)) && n) && ((*d = *s) != c); n--, s++, d++)
      ;

    if (((uintptr_t) s) & ((sizeof(size_t)) - 1))
      goto tail;
    size_t k = (((size_t) (-1)) / 255) * c;
    wd = (void *) d;
    ws = (const void *) s;
    for (; (n >= (sizeof(size_t))) && (!(((((*ws) ^ k) - (((size_t) (-1)) / 255)) & (~((*ws) ^ k))) & ((((size_t) (-1)) / 255) * ((255 / 2) + 1)))); n -= sizeof(size_t), ws++, wd++)
      *wd = *ws;

    d = (void *) wd;
    s = (const void *) ws;
  }
  for (; n && ((*d = *s) != c); n--, s++, d++)
    ;

  tail:
  if (n)
    return d + 1;

  return 0;
}

