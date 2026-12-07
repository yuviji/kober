typedef unsigned long size_t;
size_t strlen(const char *);
typedef unsigned long uintptr_t;
char *__strchrnul(const char *s, int c)
{
  c = (unsigned char) c;
  if (!c)
    return ((char *) s) + strlen(s);
  typedef size_t word;
  const word *w;
  for (; ((uintptr_t) s) % (sizeof(size_t)); s++)
    if ((!(*s)) || ((*((unsigned char *) s)) == c))
    return (char *) s;

  size_t k = (((size_t) (-1)) / 255) * c;
  for (w = (void *) s; (!((((*w) - (((size_t) (-1)) / 255)) & (~(*w))) & ((((size_t) (-1)) / 255) * ((255 / 2) + 1)))) && (!(((((*w) ^ k) - (((size_t) (-1)) / 255)) & (~((*w) ^ k))) & ((((size_t) (-1)) / 255) * ((255 / 2) + 1)))); w++)
    ;

  s = (void *) w;
  for (; (*s) && ((*((unsigned char *) s)) != c); s++)
    ;

  return (char *) s;
}

