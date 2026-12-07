typedef int wchar_t;
typedef unsigned long size_t;
wchar_t *wcsncpy(wchar_t * restrict, const wchar_t * restrict, size_t);
size_t wcsnlen(const wchar_t *, size_t);
wchar_t *wcpncpy(wchar_t * restrict d, const wchar_t * restrict s, size_t n)
{
  return wcsncpy(d, s, n) + wcsnlen(s, n);
}

