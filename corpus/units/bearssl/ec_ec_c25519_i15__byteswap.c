void byteswap(unsigned char *G)
{
  int i;
  for (i = 0; i < 16; i++)
  {
    unsigned char t;
    t = G[i];
    G[i] = G[31 - i];
    G[31 - i] = t;
  }

}

