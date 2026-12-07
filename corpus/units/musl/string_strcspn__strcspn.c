typedef unsigned long size_t;
void *memset(void *, int, size_t);
char *__strchrnul(const char *, int);
size_t strcspn(const char *s, const char *c)
{
  const char *a = s;
  size_t byteset[32 / (sizeof(size_t))];
  if ((!c[0]) || (!c[1]))
    return __strchrnul(s, *c) - a;
  memset(byteset, 0, sizeof(byteset));
  for (; (*c) && (byteset[((size_t) (*((unsigned char *) c))) / (8 * (sizeof(*byteset)))] |= ((size_t) 1) << (((size_t) (*((unsigned char *) c))) % (8 * (sizeof(*byteset))))); c++)
    ;

  for (; (*s) && (!(byteset[((size_t) (*((unsigned char *) s))) / (8 * (sizeof(*byteset)))] & (((size_t) 1) << (((size_t) (*((unsigned char *) s))) % (8 * (sizeof(*byteset))))))); s++)
    ;

  return s - a;
}

