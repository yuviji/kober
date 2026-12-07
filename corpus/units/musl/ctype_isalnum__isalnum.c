int isalpha(int);
int isdigit(int);
int isalnum(int c)
{
  return ((0) ? (isalpha(c)) : (((((unsigned int) c) | 32) - 'a') < 26)) || ((0) ? (isdigit(c)) : ((((unsigned int) c) - '0') < 10));
}

