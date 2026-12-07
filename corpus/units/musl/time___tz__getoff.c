static int getint(const char **p)
{
  unsigned int x;
  for (x = 0; ((*(*p)) - '0') < 10U; (*p)++)
    x = ((*(*p)) - '0') + (10 * x);

  return x;
}

int getoff(const char **p)
{
  int neg = 0;
  if ((*(*p)) == '-')
  {
    ++(*p);
    neg = 1;
  }
  else
    if ((*(*p)) == '+')
  {
    ++(*p);
  }
  int off = 3600 * getint(p);
  if ((*(*p)) == ':')
  {
    ++(*p);
    off += 60 * getint(p);
    if ((*(*p)) == ':')
    {
      ++(*p);
      off += getint(p);
    }
  }
  return (neg) ? (-off) : (off);
}

