typedef unsigned int uint32_t;
void br_des_keysched_unit(uint32_t *skey, const void *key);
static const unsigned char QL0[] = {17, 4, 27, 23, 13, 22, 7, 18, 16, 24, 2, 20, 1, 8, 15, 26};
static const unsigned char QR0[] = {25, 19, 9, 1, 5, 11, 23, 8, 17, 0, 22, 3, 6, 20, 27, 24};
static const unsigned char QL1[] = {28, 28, 14, 11, 28, 28, 25, 0, 28, 28, 5, 9, 28, 28, 12, 21};
static const unsigned char QR1[] = {28, 28, 15, 4, 28, 28, 26, 16, 28, 28, 12, 7, 28, 28, 10, 14};
void keysched_unit(uint32_t *skey, const void *key)
{
  int i;
  br_des_keysched_unit(skey, key);
  for (i = 0; i < 16; i++)
  {
    uint32_t kl;
    uint32_t kr;
    uint32_t sk0;
    uint32_t sk1;
    int j;
    kl = skey[(i << 1) + 0];
    kr = skey[(i << 1) + 1];
    sk0 = 0;
    sk1 = 0;
    for (j = 0; j < 16; j++)
    {
      sk0 <<= 1;
      sk1 <<= 1;
      sk0 |= ((kl >> QL0[j]) & ((uint32_t) 1)) << 16;
      sk0 |= (kr >> QR0[j]) & ((uint32_t) 1);
      sk1 |= ((kl >> QL1[j]) & ((uint32_t) 1)) << 16;
      sk1 |= (kr >> QR1[j]) & ((uint32_t) 1);
    }

    skey[(i << 1) + 0] = sk0;
    skey[(i << 1) + 1] = sk1;
  }

}

