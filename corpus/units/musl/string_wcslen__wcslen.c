typedef int wchar_t;
typedef unsigned long size_t;
size_t wcslen(const wchar_t *s)
{
  const wchar_t *a;
  for (a = s; *s; s++)
    ;

  return s - a;
}

