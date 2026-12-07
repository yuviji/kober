typedef int wchar_t;
typedef unsigned long size_t;
wchar_t *wcscpy(wchar_t * restrict, const wchar_t * restrict);
size_t wcslen(const wchar_t *);
wchar_t *wcpcpy(wchar_t * restrict d, const wchar_t * restrict s)
{
  return wcscpy(d, s) + wcslen(s);
}

