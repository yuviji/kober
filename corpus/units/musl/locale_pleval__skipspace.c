inline static int __isspace(int _c)
{
  return (_c == ' ') || ((((unsigned int) _c) - '\t') < 5);
}

const char *skipspace(const char *s)
{
  while (__isspace(*s))
    s++;

  return s;
}

