typedef int wchar_t;
typedef unsigned long size_t;
wchar_t *wcschr(const wchar_t *, wchar_t);
size_t wcsspn(const wchar_t *s, const wchar_t *c)
{
  const wchar_t *a;
  for (a = s; (*s) && wcschr(c, *s); s++)
    ;

  return s - a;
}

