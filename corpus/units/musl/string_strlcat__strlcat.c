typedef unsigned long size_t;
size_t strlen(const char *);
size_t strnlen(const char *, size_t);
size_t strlcpy(char *, const char *, size_t);
size_t strlcat(char *d, const char *s, size_t n)
{
  size_t l = strnlen(d, n);
  if (l == n)
    return l + strlen(s);
  return l + strlcpy(d + l, s, n - l);
}

