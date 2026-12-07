int isdigit(int);
static const char *parse_dup_count(const char *s, int *n)
{
  *n = -1;
  if (!((0) ? (isdigit(*s)) : ((((unsigned int) (*s)) - '0') < 10)))
    return s;
  *n = 0;
  for (;;)
  {
    *n = (10 * (*n)) + ((*s) - '0');
    s++;
    if ((!((0) ? (isdigit(*s)) : ((((unsigned int) (*s)) - '0') < 10))) || ((*n) > 255))
      break;
  }

  return s;
}

const char *parse_dup(const char *s, int ere, int *pmin, int *pmax)
{
  int min;
  int max;
  s = parse_dup_count(s, &min);
  if ((*s) == ',')
    s = parse_dup_count(s + 1, &max);
  else
    max = min;
  if (((((((max < min) && (max >= 0)) || (max > 255)) || (min > 255)) || (min < 0)) || ((!ere) && ((*(s++)) != '\\'))) || ((*(s++)) != '}'))
    return 0;
  *pmin = min;
  *pmax = max;
  return s;
}

