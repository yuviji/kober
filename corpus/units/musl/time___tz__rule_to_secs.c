int __month_to_secs(int, int);
long long __year_to_secs(long long, int *);
static int days_in_month(int m, int is_leap)
{
  if (m == 2)
    return 28 + is_leap;
  else
    return 30 + ((0xad5 >> (m - 1)) & 1);
}

long long rule_to_secs(const int *rule, int year)
{
  int is_leap;
  long long t = __year_to_secs(year, &is_leap);
  int x;
  int m;
  int n;
  int d;
  if (rule[0] != 'M')
  {
    x = rule[1];
    if ((rule[0] == 'J') && ((x < 60) || (!is_leap)))
      x--;
    t += 86400 * x;
  }
  else
  {
    m = rule[1];
    n = rule[2];
    d = rule[3];
    t += __month_to_secs(m - 1, is_leap);
    int wday = ((int) ((t + (4 * 86400)) % (7 * 86400))) / 86400;
    int days = d - wday;
    if (days < 0)
      days += 7;
    if ((n == 5) && ((days + 28) >= days_in_month(m, is_leap)))
      n = 4;
    t += 86400 * (days + (7 * (n - 1)));
  }
  t += rule[4];
  return t;
}

