typedef unsigned long size_t;
int _strcolcmp(const char *lstr, const char *bstr)
{
  size_t i = 0;
  while ((lstr[i] && bstr[i]) && (bstr[i] == lstr[i]))
    i++;

  if (lstr[i] || (bstr[i] && (bstr[i] != ':')))
    return 1;
  return 0;
}

