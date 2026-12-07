typedef unsigned int uint32_t;
void br_des_keysched_unit(uint32_t *skey, const void *key);
static const unsigned char PC2left[] = {16, 3, 7, 24, 20, 11, 24, 13, 2, 10, 24, 22, 5, 15, 23, 1, 9, 21, 12, 24, 6, 4, 14, 18, 8, 17, 0, 19};
static const unsigned char PC2right[] = {8, 18, 24, 6, 22, 15, 3, 10, 12, 19, 5, 14, 11, 24, 4, 23, 16, 9, 24, 20, 2, 24, 7, 13, 0, 21, 17, 1};
void keysched_unit(uint32_t *skey, const void *key)
{
  int i;
  br_des_keysched_unit(skey, key);
  for (i = 0; i < 16; i++)
  {
    uint32_t xl;
    uint32_t xr;
    uint32_t ul;
    uint32_t ur;
    int j;
    xl = skey[(i << 1) + 0];
    xr = skey[(i << 1) + 1];
    ul = 0;
    ur = 0;
    for (j = 0; j < 28; j++)
    {
      ul |= (xl & 1) << PC2left[j];
      ur |= (xr & 1) << PC2right[j];
      xl >>= 1;
      xr >>= 1;
    }

    skey[(i << 1) + 0] = ul;
    skey[(i << 1) + 1] = ur;
  }

}

