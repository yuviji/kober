typedef unsigned int uint32_t;
void br_aes_ct_skey_expand(uint32_t *skey, unsigned int num_rounds, const uint32_t *comp_skey)
{
  unsigned int u;
  unsigned int v;
  unsigned int n;
  n = (num_rounds + 1) << 2;
  for (u = 0, v = 0; u < n; u++, v += 2)
  {
    uint32_t x;
    uint32_t y;
    x = (y = comp_skey[u]);
    x &= 0x55555555;
    skey[v + 0] = x | (x << 1);
    y &= 0xAAAAAAAA;
    skey[v + 1] = y | (y >> 1);
  }

}

