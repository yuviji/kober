typedef int wchar_t;
typedef unsigned long size_t;
wchar_t *wcscpy(wchar_t * restrict, const wchar_t * restrict);
size_t wcslen(const wchar_t *);
wchar_t *wcscat(wchar_t * restrict dest, const wchar_t * restrict src)
{
  wcscpy(dest + wcslen(dest), src);
  return dest;
}

