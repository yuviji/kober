int isdigit(int);
typedef unsigned long size_t;
int strverscmp(const char *l0, const char *r0)
{
  const unsigned char *l = (const void *) l0;
  const unsigned char *r = (const void *) r0;
  size_t i;
  size_t dp;
  size_t j;
  int z = 1;
  for (dp = (i = 0); l[i] == r[i]; i++)
  {
    int c = l[i];
    if (!c)
      return 0;
    if (!((0) ? (isdigit(c)) : ((((unsigned int) c) - '0') < 10)))
      dp = i + 1, z = 1;
    else
      if (c != '0')
      z = 0;
  }

  if (((l[dp] - '1') < 9U) && ((r[dp] - '1') < 9U))
  {
    for (j = i; (0) ? (isdigit(l[j])) : ((((unsigned int) l[j]) - '0') < 10); j++)
      if (!((0) ? (isdigit(r[j])) : ((((unsigned int) r[j]) - '0') < 10)))
      return 1;

    if ((0) ? (isdigit(r[j])) : ((((unsigned int) r[j]) - '0') < 10))
      return -1;
  }
  else
    if ((z && (dp < i)) && (((0) ? (isdigit(l[i])) : ((((unsigned int) l[i]) - '0') < 10)) || ((0) ? (isdigit(r[i])) : ((((unsigned int) r[i]) - '0') < 10))))
  {
    return ((unsigned char) (l[i] - '0')) - ((unsigned char) (r[i] - '0'));
  }
  return l[i] - r[i];
}

