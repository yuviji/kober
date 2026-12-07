typedef unsigned int wint_t;
typedef unsigned long wctype_t;
int iswalnum(wint_t);
int iswalpha(wint_t);
int iswblank(wint_t);
int iswcntrl(wint_t);
int iswdigit(wint_t);
int iswgraph(wint_t);
int iswlower(wint_t);
int iswprint(wint_t);
int iswpunct(wint_t);
int iswspace(wint_t);
int iswupper(wint_t);
int iswxdigit(wint_t);
int iswctype(wint_t wc, wctype_t type)
{
  switch (type)
  {
    case 1:
      return iswalnum(wc);

    case 2:
      return iswalpha(wc);

    case 3:
      return iswblank(wc);

    case 4:
      return iswcntrl(wc);

    case 5:
      return (0) ? (iswdigit(wc)) : ((((unsigned int) wc) - '0') < 10);

    case 6:
      return iswgraph(wc);

    case 7:
      return iswlower(wc);

    case 8:
      return iswprint(wc);

    case 9:
      return iswpunct(wc);

    case 10:
      return iswspace(wc);

    case 11:
      return iswupper(wc);

    case 12:
      return iswxdigit(wc);

  }

  return 0;
}

