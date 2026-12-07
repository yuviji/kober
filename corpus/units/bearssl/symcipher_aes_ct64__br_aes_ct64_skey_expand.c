typedef unsigned long uint64_t;
void br_aes_ct64_skey_expand(uint64_t *skey, unsigned int num_rounds, const uint64_t *comp_skey)
{
  unsigned int u;
  unsigned int v;
  unsigned int n;
  n = (num_rounds + 1) << 1;
  for (u = 0, v = 0; u < n; u++, v += 4)
  {
    uint64_t x0;
    uint64_t x1;
    uint64_t x2;
    uint64_t x3;
    x0 = (x1 = (x2 = (x3 = comp_skey[u])));
    x0 &= (uint64_t) 0x1111111111111111;
    x1 &= (uint64_t) 0x2222222222222222;
    x2 &= (uint64_t) 0x4444444444444444;
    x3 &= (uint64_t) 0x8888888888888888;
    x1 >>= 1;
    x2 >>= 2;
    x3 >>= 3;
    skey[v + 0] = (x0 << 4) - x0;
    skey[v + 1] = (x1 << 4) - x1;
    skey[v + 2] = (x2 << 4) - x2;
    skey[v + 3] = (x3 << 4) - x3;
  }

}

