typedef unsigned long size_t;
void *malloc(size_t);
void *memcpy(void * restrict, const void * restrict, size_t);
size_t strlen(const char *);
char *strdup(const char *s)
{
  size_t l = strlen(s);
  char *d = malloc(l + 1);
  if (!d)
    return (void *) 0;
  return memcpy(d, s, l + 1);
}

