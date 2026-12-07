typedef unsigned long size_t;
size_t strlen(const char *);
char *strncat(char * restrict d, const char * restrict s, size_t n)
{
  char *a = d;
  d += strlen(d);
  while (n && (*s))
    n--, *(d++) = *(s++);

  *(d++) = 0;
  return a;
}

