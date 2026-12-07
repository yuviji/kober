typedef unsigned int uint32_t;
void br_des_ct_skey_expand(uint32_t *sk_exp, unsigned int num_rounds, const uint32_t *skey)
{
  num_rounds <<= 4;
  while ((num_rounds--) > 0)
  {
    uint32_t v;
    uint32_t w0;
    uint32_t w1;
    uint32_t w2;
    uint32_t w3;
    v = *(skey++);
    w0 = v & 0x11111111;
    w1 = (v >> 1) & 0x11111111;
    w2 = (v >> 2) & 0x11111111;
    w3 = (v >> 3) & 0x11111111;
    *(sk_exp++) = (w0 << 4) - w0;
    *(sk_exp++) = (w1 << 4) - w1;
    *(sk_exp++) = (w2 << 4) - w2;
    *(sk_exp++) = (w3 << 4) - w3;
    v = *(skey++);
    w0 = v & 0x11111111;
    w1 = (v >> 1) & 0x11111111;
    *(sk_exp++) = (w0 << 4) - w0;
    *(sk_exp++) = (w1 << 4) - w1;
  }

}

