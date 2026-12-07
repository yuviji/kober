struct st
{
  unsigned long r;
  unsigned long n;
  int op;
};
const char *parseop(struct st *st, const char *s)
{
  static const char opch[11] = "|&=!><+-*%/";
  static const char opch2[6] = "|&====";
  int i;
  for (i = 0; i < 11; i++)
    if ((*s) == opch[i])
  {
    if ((i < 6) && (s[1] == opch2[i]))
    {
      st->op = i;
      return s + 2;
    }
    if (i >= 4)
    {
      st->op = i + 2;
      return s + 1;
    }
    break;
  }

  st->op = 13;
  return s;
}

