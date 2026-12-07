static const unsigned char b64[] = "./0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
char *to64(char *s, unsigned int u, int n)
{
  while ((--n) >= 0)
  {
    *(s++) = b64[u % 64];
    u /= 64;
  }

  return s;
}

