void getname(char *d, const char **p)
{
  int i;
  if ((*(*p)) == '<')
  {
    ++(*p);
    for (i = 0; (*p)[i] && ((*p)[i] != '>'); i++)
      if (i < 6)
      d[i] = (*p)[i];

    if ((*p)[i])
      ++(*p);
  }
  else
  {
    for (i = 0; (((*p)[i] | 32) - 'a') < 26U; i++)
      if (i < 6)
      d[i] = (*p)[i];

  }
  *p += i;
  d[(i < 6) ? (i) : (6)] = 0;
}

