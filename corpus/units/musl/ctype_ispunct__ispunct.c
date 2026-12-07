int isalnum(int);
int isgraph(int);
int ispunct(int c)
{
  return ((0) ? (isgraph(c)) : ((((unsigned int) c) - 0x21) < 0x5e)) && (!isalnum(c));
}

