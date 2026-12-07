typedef unsigned long size_t;
unsigned long strtoul(const char * restrict, char ** restrict, int);
typedef int nl_item;
char *nl_langinfo(nl_item);
struct tm
{
  int tm_sec;
  int tm_min;
  int tm_hour;
  int tm_mday;
  int tm_mon;
  int tm_year;
  int tm_wday;
  int tm_yday;
  int tm_isdst;
  long __tm_gmtoff;
  const char *__tm_zone;
};
int isdigit(int);
inline static int __isspace(int _c)
{
  return (_c == ' ') || ((((unsigned int) _c) - '\t') < 5);
}

size_t strlen(const char *);
int strncasecmp(const char *, const char *, size_t);
char *strptime(const char * restrict s, const char * restrict f, struct tm * restrict tm)
{
  int i;
  int w;
  int neg;
  int adj;
  int min;
  int range;
  int *dest;
  int dummy;
  const char *ex;
  size_t len;
  int want_century = 0;
  int century = 0;
  int relyear = 0;
  while (*f)
  {
    if ((*f) != '%')
    {
      if (__isspace(*f))
        for (; (*s) && __isspace(*s); s++)
        ;

      else
        if ((*s) != (*f))
        return 0;
      else
        s++;
      f++;
      continue;
    }
    f++;
    if ((*f) == '+')
      f++;
    if ((0) ? (isdigit(*f)) : ((((unsigned int) (*f)) - '0') < 10))
    {
      char *new_f;
      w = strtoul(f, &new_f, 10);
      f = new_f;
    }
    else
    {
      w = -1;
    }
    adj = 0;
    switch (*(f++))
    {
      case 'a':

      case 'A':
        dest = &tm->tm_wday;
        min = 0x20000;
        range = 7;
        goto symbolic_range;

      case 'b':

      case 'B':

      case 'h':
        dest = &tm->tm_mon;
        min = 0x2000E;
        range = 12;
        goto symbolic_range;

      case 'c':
        s = strptime(s, nl_langinfo(0x20028), tm);
        if (!s)
        return 0;
        break;

      case 'C':
        dest = &century;
        if (w < 0)
        w = 2;
        want_century |= 2;
        goto numeric_digits;

      case 'd':

      case 'e':
        dest = &tm->tm_mday;
        min = 1;
        range = 31;
        goto numeric_range;

      case 'D':
        s = strptime(s, "%m/%d/%y", tm);
        if (!s)
        return 0;
        break;

      case 'H':
        dest = &tm->tm_hour;
        min = 0;
        range = 24;
        goto numeric_range;

      case 'I':
        dest = &tm->tm_hour;
        min = 1;
        range = 12;
        goto numeric_range;

      case 'j':
        dest = &tm->tm_yday;
        min = 1;
        range = 366;
        adj = 1;
        goto numeric_range;

      case 'm':
        dest = &tm->tm_mon;
        min = 1;
        range = 12;
        adj = 1;
        goto numeric_range;

      case 'M':
        dest = &tm->tm_min;
        min = 0;
        range = 60;
        goto numeric_range;

      case 'n':

      case 't':
        for (; (*s) && __isspace(*s); s++)
        ;

        break;

      case 'p':
        ex = nl_langinfo(0x20026);
        len = strlen(ex);
        if (!strncasecmp(s, ex, len))
      {
        tm->tm_hour %= 12;
        s += len;
        break;
      }
        ex = nl_langinfo(0x20027);
        len = strlen(ex);
        if (!strncasecmp(s, ex, len))
      {
        tm->tm_hour %= 12;
        tm->tm_hour += 12;
        s += len;
        break;
      }
        return 0;

      case 'r':
        s = strptime(s, nl_langinfo(0x2002B), tm);
        if (!s)
        return 0;
        break;

      case 'R':
        s = strptime(s, "%H:%M", tm);
        if (!s)
        return 0;
        break;

      case 'S':
        dest = &tm->tm_sec;
        min = 0;
        range = 61;
        goto numeric_range;

      case 'T':
        s = strptime(s, "%H:%M:%S", tm);
        if (!s)
        return 0;
        break;

      case 'U':

      case 'W':
        dest = &dummy;
        min = 0;
        range = 54;
        goto numeric_range;

      case 'w':
        dest = &tm->tm_wday;
        min = 0;
        range = 7;
        goto numeric_range;

      case 'x':
        s = strptime(s, nl_langinfo(0x20029), tm);
        if (!s)
        return 0;
        break;

      case 'X':
        s = strptime(s, nl_langinfo(0x2002A), tm);
        if (!s)
        return 0;
        break;

      case 'y':
        dest = &relyear;
        w = 2;
        want_century |= 1;
        goto numeric_digits;

      case 'Y':
        dest = &tm->tm_year;
        if (w < 0)
        w = 4;
        adj = 1900;
        want_century = 0;
        goto numeric_digits;

      case '%':
        if ((*(s++)) != '%')
        return 0;
        break;

      default:
        return 0;
        numeric_range:
      if (!((0) ? (isdigit(*s)) : ((((unsigned int) (*s)) - '0') < 10)))
        return 0;

        *dest = 0;
        for (i = 1; (i <= (min + range)) && ((0) ? (isdigit(*s)) : ((((unsigned int) (*s)) - '0') < 10)); i *= 10)
        *dest = (((*dest) * 10) + (*(s++))) - '0';

        if (((*dest) - min) >= ((unsigned int) range))
        return 0;
        *dest -= adj;
        switch (((char *) dest) - ((char *) tm))
      {
        case __builtin_offsetof(struct tm, tm_yday):
          ;

      }

        goto update;
        numeric_digits:
      neg = 0;

        if ((*s) == '+')
        s++;
      else
        if ((*s) == '-')
        neg = 1, s++;
        if (!((0) ? (isdigit(*s)) : ((((unsigned int) (*s)) - '0') < 10)))
        return 0;
        for (*dest = (i = 0); (i < w) && ((0) ? (isdigit(*s)) : ((((unsigned int) (*s)) - '0') < 10)); i++)
        *dest = (((*dest) * 10) + (*(s++))) - '0';

        if (neg)
        *dest = -(*dest);
        *dest -= adj;
        goto update;
        symbolic_range:
      for (i = (2 * range) - 1; i >= 0; i--)
      {
        ex = nl_langinfo(min + i);
        len = strlen(ex);
        if (strncasecmp(s, ex, len))
          continue;
        s += len;
        *dest = i % range;
        break;
      }


        if (i < 0)
        return 0;
        goto update;
        update:
      ;


    }

  }

  if (want_century)
  {
    tm->tm_year = relyear;
    if (want_century & 2)
      tm->tm_year += (century * 100) - 1900;
    else
      if (tm->tm_year <= 68)
      tm->tm_year += 100;
  }
  return (char *) s;
}

