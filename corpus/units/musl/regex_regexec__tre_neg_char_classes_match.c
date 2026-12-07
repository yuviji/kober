typedef unsigned int wint_t;
typedef unsigned long wctype_t;
int iswctype(wint_t, wctype_t);
wint_t towlower(wint_t);
wint_t towupper(wint_t);
int iswctype(wint_t, wctype_t);
wint_t towlower(wint_t);
wint_t towupper(wint_t);
typedef wint_t tre_cint_t;
typedef wctype_t tre_ctype_t;
int tre_neg_char_classes_match(tre_ctype_t *classes, tre_cint_t wc, int icase)
{
  while ((*classes) != ((tre_ctype_t) 0))
    if (((!icase) && iswctype(wc, *classes)) || (icase && (iswctype(towupper(wc), *classes) || iswctype(towlower(wc), *classes))))
    return 1;
  else
    classes++;

  return 0;
}

