typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

inline static uint32_t EQ(uint32_t x, uint32_t y)
{
  uint32_t q;
  q = x ^ y;
  return NOT((q | (-q)) >> 31);
}

inline static uint32_t NEQ(uint32_t x, uint32_t y)
{
  uint32_t q;
  q = x ^ y;
  return (q | (-q)) >> 31;
}

void br_ccopy(uint32_t ctl, void *dst, const void *src, size_t len);
inline static void br_i15_zero(uint16_t *x, uint16_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 15) >> 4) * (sizeof(*x)));
}

void br_i15_muladd_small(uint16_t *x, uint16_t z, const uint16_t *m);
void br_i15_montymul(uint16_t *d, const uint16_t *x, const uint16_t *y, const uint16_t *m, uint16_t m0i);
void br_i15_to_monty(uint16_t *x, const uint16_t *m);
void br_i15_from_monty(uint16_t *x, const uint16_t *m, uint16_t m0i);
uint32_t br_i15_modpow_opt(uint16_t *x, const unsigned char *e, size_t elen, const uint16_t *m, uint16_t m0i, uint16_t *tmp, size_t twlen)
{
  size_t mlen;
  size_t mwlen;
  uint16_t *t1;
  uint16_t *t2;
  uint16_t *base;
  size_t u;
  size_t v;
  uint32_t acc;
  int acc_len;
  int win_len;
  mwlen = (m[0] + 31) >> 4;
  mlen = mwlen * (sizeof(m[0]));
  mwlen += mwlen & 1;
  t1 = tmp;
  t2 = tmp + mwlen;
  if (twlen < (mwlen << 1))
  {
    return 0;
  }
  for (win_len = 5; win_len > 1; win_len--)
  {
    if ((((((uint32_t) 1) << win_len) + 1) * mwlen) <= twlen)
    {
      break;
    }
  }

  br_i15_to_monty(x, m);
  if (win_len == 1)
  {
    memcpy(t2, x, mlen);
  }
  else
  {
    memcpy(t2 + mwlen, x, mlen);
    base = t2 + mwlen;
    for (u = 2; u < (((unsigned int) 1) << win_len); u++)
    {
      br_i15_montymul(base + mwlen, base, x, m, m0i);
      base += mwlen;
    }

  }
  br_i15_zero(x, m[0]);
  x[(m[0] + 15) >> 4] = 1;
  br_i15_muladd_small(x, 0, m);
  acc = 0;
  acc_len = 0;
  while ((acc_len > 0) || (elen > 0))
  {
    int i;
    int k;
    uint32_t bits;
    k = win_len;
    if (acc_len < win_len)
    {
      if (elen > 0)
      {
        acc = (acc << 8) | (*(e++));
        elen--;
        acc_len += 8;
      }
      else
      {
        k = acc_len;
      }
    }
    bits = (acc >> (acc_len - k)) & ((((uint32_t) 1) << k) - 1);
    acc_len -= k;
    for (i = 0; i < k; i++)
    {
      br_i15_montymul(t1, x, x, m, m0i);
      memcpy(x, t1, mlen);
    }

    if (win_len > 1)
    {
      br_i15_zero(t2, m[0]);
      base = t2 + mwlen;
      for (u = 1; u < (((uint32_t) 1) << k); u++)
      {
        uint32_t mask;
        mask = -EQ(u, bits);
        for (v = 1; v < mwlen; v++)
        {
          t2[v] |= mask & base[v];
        }

        base += mwlen;
      }

    }
    br_i15_montymul(t1, x, t2, m, m0i);
    br_ccopy(NEQ(bits, 0), x, t1, mlen);
  }

  br_i15_from_monty(x, m, m0i);
  return 1;
}

