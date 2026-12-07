typedef unsigned long size_t;
size_t strcspn(const char *, const char *);
size_t strspn(const char *, const char *);
char *strtok_r(char * restrict s, const char * restrict sep, char ** restrict p)
{
  if ((!s) && (!(s = *p)))
    return (void *) 0;
  s += strspn(s, sep);
  if (!(*s))
    return *p = 0;
  *p = s + strcspn(s, sep);
  if (*(*p))
    *((*p)++) = 0;
  else
    *p = 0;
  return s;
}

