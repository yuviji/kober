int tolower(int);
int strcasecmp(const char *_l, const char *_r)
{
  const unsigned char *l = (void *) _l;
  const unsigned char *r = (void *) _r;
  for (; ((*l) && (*r)) && (((*l) == (*r)) || (tolower(*l) == tolower(*r))); l++, r++)
    ;

  return tolower(*l) - tolower(*r);
}

