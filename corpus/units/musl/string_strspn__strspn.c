typedef unsigned long size_t;
size_t strspn(const char *s, const char *c)
{
  const char *a = s;
  size_t byteset[32 / (sizeof(size_t))] = {0};
  if (!c[0])
    return 0;
  if (!c[1])
  {
    for (; (*s) == (*c); s++)
      ;

    return s - a;
  }
  for (; (*c) && (byteset[((size_t) (*((unsigned char *) c))) / (8 * (sizeof(*byteset)))] |= ((size_t) 1) << (((size_t) (*((unsigned char *) c))) % (8 * (sizeof(*byteset))))); c++)
    ;

  for (; (*s) && (byteset[((size_t) (*((unsigned char *) s))) / (8 * (sizeof(*byteset)))] & (((size_t) 1) << (((size_t) (*((unsigned char *) s))) % (8 * (sizeof(*byteset)))))); s++)
    ;

  return s - a;
}

