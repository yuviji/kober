typedef unsigned long size_t;
size_t strlen(const char *);
typedef unsigned long uintptr_t;
size_t strlcpy(char *d, const char *s, size_t n)
{
  char *d0 = d;
  size_t *wd;
  if (!(n--))
    goto finish;
  typedef size_t word;
  const word *ws;
  if ((((uintptr_t) s) & ((sizeof(size_t)) - 1)) == (((uintptr_t) d) & ((sizeof(size_t)) - 1)))
  {
    for (; ((((uintptr_t) s) & ((sizeof(size_t)) - 1)) && n) && (*d = *s); n--, s++, d++)
      ;

    if (n && (*s))
    {
      wd = (void *) d;
      ws = (const void *) s;
      for (; (n >= (sizeof(size_t))) && (!((((*ws) - (((size_t) (-1)) / 255)) & (~(*ws))) & ((((size_t) (-1)) / 255) * ((255 / 2) + 1)))); n -= sizeof(size_t), ws++, wd++)
        *wd = *ws;

      d = (void *) wd;
      s = (const void *) ws;
    }
  }
  for (; n && (*d = *s); n--, s++, d++)
    ;

  *d = 0;
  finish:
  return (d - d0) + strlen(s);

}

