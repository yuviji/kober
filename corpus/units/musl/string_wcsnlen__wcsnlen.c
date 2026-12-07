typedef int wchar_t;
typedef unsigned long size_t;
wchar_t *wmemchr(const wchar_t *, wchar_t, size_t);
size_t wcsnlen(const wchar_t *s, size_t n)
{
  const wchar_t *z = wmemchr(s, 0, n);
  if (z)
    n = z - s;
  return n;
}

