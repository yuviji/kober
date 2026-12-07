typedef unsigned long size_t;
size_t strlen(const char *);
void *__memrchr(const void *, int, size_t);
char *strrchr(const char *s, int c)
{
  return __memrchr(s, c, strlen(s) + 1);
}

