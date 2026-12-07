static int getint(const char **p)
{
  unsigned int x;
  for (x = 0; ((*(*p)) - '0') < 10U; (*p)++)
    x = ((*(*p)) - '0') + (10 * x);

  return x;
}

static int getoff(const char **p)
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

void getrule(const char **p, int rule[5])
{
  int r = rule[0] = *(*p);
  if (r != 'M')
  {
    if (r == 'J')
      ++(*p);
    else
      rule[0] = 0;
    rule[1] = getint(p);
  }
  else
  {
    ++(*p);
    rule[1] = getint(p);
    ++(*p);
    rule[2] = getint(p);
    ++(*p);
    rule[3] = getint(p);
  }
  if ((*(*p)) == '/')
  {
    ++(*p);
    rule[4] = getoff(p);
  }
  else
  {
    rule[4] = 7200;
  }
}

