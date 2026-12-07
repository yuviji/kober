typedef unsigned long size_t;
typedef unsigned long uintptr_t;
char *__stpcpy(char * restrict d, const char * restrict s)
{
  typedef size_t word;
  word *wd;
  const word *ws;
  if ((((uintptr_t) s) % (sizeof(size_t))) == (((uintptr_t) d) % (sizeof(size_t))))
  {
    for (; ((uintptr_t) s) % (sizeof(size_t)); s++, d++)
      if (!(*d = *s))
      return d;

    wd = (void *) d;
    ws = (const void *) s;
    for (; !((((*ws) - (((size_t) (-1)) / 255)) & (~(*ws))) & ((((size_t) (-1)) / 255) * ((255 / 2) + 1))); *(wd++) = *(ws++))
      ;

    d = (void *) wd;
    s = (const void *) ws;
  }
  for (; *d = *s; s++, d++)
    ;

  return d;
}

