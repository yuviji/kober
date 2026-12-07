typedef unsigned long size_t;
typedef unsigned long uintptr_t;
size_t strlen(const char *s)
{
  const char *a = s;
  typedef size_t word;
  const word *w;
  for (; ((uintptr_t) s) % (sizeof(size_t)); s++)
    if (!(*s))
    return s - a;

  for (w = (const void *) s; !((((*w) - (((size_t) (-1)) / 255)) & (~(*w))) & ((((size_t) (-1)) / 255) * ((255 / 2) + 1))); w++)
    ;

  s = (const void *) w;
  for (; *s; s++)
    ;

  return s - a;
}

