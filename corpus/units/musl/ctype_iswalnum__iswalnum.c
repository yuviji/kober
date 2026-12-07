typedef unsigned int wint_t;
int iswalpha(wint_t);
int iswdigit(wint_t);
int iswalnum(wint_t wc)
{
  return ((0) ? (iswdigit(wc)) : ((((unsigned int) wc) - '0') < 10)) || iswalpha(wc);
}

