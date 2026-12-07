int isdigit(int);
inline static int __isspace(int _c)
{
  return (_c == ' ') || ((((unsigned int) _c) - '\t') < 5);
}

long atol(const char *s)
{
  long n = 0;
  int neg = 0;
  while (__isspace(*s))
    s++;

  switch (*s)
  {
    case '-':
      neg = 1;

    case '+':
      s++;

  }

  while ((0) ? (isdigit(*s)) : ((((unsigned int) (*s)) - '0') < 10))
    n = (10 * n) - ((*(s++)) - '0');

  return (neg) ? (n) : (-n);
}

