typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned long uintptr_t;
char *__stpncpy(char * restrict d, const char * restrict s, size_t n)
{
  typedef size_t word;
  word *wd;
  const word *ws;
  if ((((uintptr_t) s) & ((sizeof(size_t)) - 1)) == (((uintptr_t) d) & ((sizeof(size_t)) - 1)))
  {
    for (; ((((uintptr_t) s) & ((sizeof(size_t)) - 1)) && n) && (*d = *s); n--, s++, d++)
      ;

    if ((!n) || (!(*s)))
      goto tail;
    wd = (void *) d;
    ws = (const void *) s;
    for (; (n >= (sizeof(size_t))) && (!((((*ws) - (((size_t) (-1)) / 255)) & (~(*ws))) & ((((size_t) (-1)) / 255) * ((255 / 2) + 1)))); n -= sizeof(size_t), ws++, wd++)
      *wd = *ws;

    d = (void *) wd;
    s = (const void *) ws;
  }
  for (; n && (*d = *s); n--, s++, d++)
    ;

  tail:
  memset(d, 0, n);

  return d;
}

