typedef unsigned long size_t;
size_t strlen(const char *);
int strncasecmp(const char *, const char *, size_t);
char *strcasestr(const char *h, const char *n)
{
  size_t l = strlen(n);
  for (; *h; h++)
    if (!strncasecmp(h, n, l))
    return (char *) h;

  return 0;
}

