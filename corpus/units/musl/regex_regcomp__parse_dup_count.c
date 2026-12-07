int isdigit(int);
const char *parse_dup_count(const char *s, int *n)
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

