typedef unsigned int wint_t;
int iswcntrl(wint_t wc)
{
  return (((((unsigned int) wc) < 32) || (((unsigned int) (wc - 0x7f)) < 33)) || (((unsigned int) (wc - 0x2028)) < 2)) || (((unsigned int) (wc - 0xfff9)) < 3);
}

