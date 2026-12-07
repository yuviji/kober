typedef int wchar_t;
typedef unsigned long size_t;
size_t wcscspn(const wchar_t *, const wchar_t *);
size_t wcsspn(const wchar_t *, const wchar_t *);
wchar_t *wcstok(wchar_t * restrict s, const wchar_t * restrict sep, wchar_t ** restrict p)
{
  if ((!s) && (!(s = *p)))
    return (void *) 0;
  s += wcsspn(s, sep);
  if (!(*s))
    return *p = 0;
  *p = s + wcscspn(s, sep);
  if (*(*p))
    *((*p)++) = 0;
  else
    *p = 0;
  return s;
}

