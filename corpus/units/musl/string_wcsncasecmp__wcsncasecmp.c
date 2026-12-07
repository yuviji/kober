typedef int wchar_t;
typedef unsigned long size_t;
typedef unsigned int wint_t;
wint_t towlower(wint_t);
wint_t towlower(wint_t);
int wcsncasecmp(const wchar_t *l, const wchar_t *r, size_t n)
{
  if (!(n--))
    return 0;
  for (; (((*l) && (*r)) && n) && (((*l) == (*r)) || (towlower(*l) == towlower(*r))); l++, r++, n--)
    ;

  return towlower(*l) - towlower(*r);
}

