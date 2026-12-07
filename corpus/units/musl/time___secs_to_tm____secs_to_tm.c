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
int __secs_to_tm(long long t, struct tm *tm)
{
  long long days;
  long long secs;
  long long years;
  int remdays;
  int remsecs;
  int remyears;
  int qc_cycles;
  int c_cycles;
  int q_cycles;
  int months;
  int wday;
  int yday;
  int leap;
  static const char days_in_month[] = {31, 30, 31, 30, 31, 31, 30, 31, 30, 31, 31, 29};
  if ((t < (((-1) - 0x7fffffff) * 31622400LL)) || (t > (0x7fffffff * 31622400LL)))
    return -1;
  secs = t - (946684800LL + (86400 * (31 + 29)));
  days = secs / 86400;
  remsecs = secs % 86400;
  if (remsecs < 0)
  {
    remsecs += 86400;
    days--;
  }
  wday = (3 + days) % 7;
  if (wday < 0)
    wday += 7;
  qc_cycles = days / ((365 * 400) + 97);
  remdays = days % ((365 * 400) + 97);
  if (remdays < 0)
  {
    remdays += (365 * 400) + 97;
    qc_cycles--;
  }
  c_cycles = remdays / ((365 * 100) + 24);
  if (c_cycles == 4)
    c_cycles--;
  remdays -= c_cycles * ((365 * 100) + 24);
  q_cycles = remdays / ((365 * 4) + 1);
  if (q_cycles == 25)
    q_cycles--;
  remdays -= q_cycles * ((365 * 4) + 1);
  remyears = remdays / 365;
  if (remyears == 4)
    remyears--;
  remdays -= remyears * 365;
  leap = (!remyears) && (q_cycles || (!c_cycles));
  yday = ((remdays + 31) + 28) + leap;
  if (yday >= (365 + leap))
    yday -= 365 + leap;
  years = ((remyears + (4 * q_cycles)) + (100 * c_cycles)) + (400LL * qc_cycles);
  for (months = 0; days_in_month[months] <= remdays; months++)
    remdays -= days_in_month[months];

  if (months >= 10)
  {
    months -= 12;
    years++;
  }
  if (((years + 100) > 0x7fffffff) || ((years + 100) < ((-1) - 0x7fffffff)))
    return -1;
  tm->tm_year = years + 100;
  tm->tm_mon = months + 2;
  tm->tm_mday = remdays + 1;
  tm->tm_wday = wday;
  tm->tm_yday = yday;
  tm->tm_hour = remsecs / 3600;
  tm->tm_min = (remsecs / 60) % 60;
  tm->tm_sec = remsecs % 60;
  return 0;
}

