typedef unsigned long wctype_t;
int strcmp(const char *, const char *);
wctype_t wctype(const char *s)
{
  int i;
  const char *p;
  static const char names[] = "alnum\0alpha\0blank\0cntrl\0digit\0graph\0lower\0print\0punct\0space\0upper\0xdigit";
  for (i = 1, p = names; *p; i++, p += 6)
    if (((*s) == (*p)) && (!strcmp(s, p)))
    return i;

  return 0;
}

