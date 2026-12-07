struct st
{
  unsigned long r;
  unsigned long n;
  int op;
};
int binop(struct st *st, int op, unsigned long left)
{
  unsigned long a = left;
  unsigned long b = st->r;
  switch (op)
  {
    case 0:
      st->r = a || b;
      return 0;

    case 1:
      st->r = a && b;
      return 0;

    case 2:
      st->r = a == b;
      return 0;

    case 3:
      st->r = a != b;
      return 0;

    case 4:
      st->r = a >= b;
      return 0;

    case 5:
      st->r = a <= b;
      return 0;

    case 6:
      st->r = a > b;
      return 0;

    case 7:
      st->r = a < b;
      return 0;

    case 8:
      st->r = a + b;
      return 0;

    case 9:
      st->r = a - b;
      return 0;

    case 10:
      st->r = a * b;
      return 0;

    case 11:
      if (b)
    {
      st->r = a % b;
      return 0;
    }
      return 1;

    case 12:
      if (b)
    {
      st->r = a / b;
      return 0;
    }
      return 1;

  }

  return 1;
}

