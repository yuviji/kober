typedef int wchar_t;
typedef unsigned long size_t;
wchar_t *wmemset(wchar_t *, wchar_t, size_t);
wchar_t *wcsncpy(wchar_t * restrict d, const wchar_t * restrict s, size_t n)
{
  wchar_t *a = d;
  while (n && (*s))
    n--, *(d++) = *(s++);

  wmemset(d, 0, n);
  return a;
}

