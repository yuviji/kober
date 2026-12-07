typedef int wchar_t;
typedef unsigned long size_t;
void *malloc(size_t);
size_t wcslen(const wchar_t *);
wchar_t *wmemcpy(wchar_t * restrict, const wchar_t * restrict, size_t);
wchar_t *wcsdup(const wchar_t *s)
{
  size_t l = wcslen(s);
  wchar_t *d = malloc((l + 1) * (sizeof(wchar_t)));
  if (!d)
    return (void *) 0;
  return wmemcpy(d, s, l + 1);
}

