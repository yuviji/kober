typedef unsigned long size_t;
void *lfind(const void *key, const void *base, size_t *nelp, size_t width, int (*compar)(const void *, const void *))
{
  char (*p)[width] = (void *) base;
  size_t n = *nelp;
  size_t i;
  for (i = 0; i < n; i++)
    if (compar(key, p[i]) == 0)
    return p[i];

  return 0;
}

