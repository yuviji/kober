typedef int wchar_t;
typedef unsigned long size_t;
wchar_t *wcschr(const wchar_t *, wchar_t);
size_t wcslen(const wchar_t *);
size_t wcscspn(const wchar_t *s, const wchar_t *c)
{
  const wchar_t *a;
  if (!c[0])
    return wcslen(s);
  if (!c[1])
    return (s = wcschr(a = s, *c)) ? (s - a) : (wcslen(a));
  for (a = s; (*s) && (!wcschr(c, *s)); s++)
    ;

  return s - a;
}

