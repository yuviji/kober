typedef unsigned int wint_t;
int iswprint(wint_t);
int iswspace(wint_t);
int iswgraph(wint_t wc)
{
  return (!iswspace(wc)) && iswprint(wc);
}

