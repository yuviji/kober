typedef unsigned long size_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
uint32_t br_i31_modpow_opt(uint32_t *x, const unsigned char *e, size_t elen, const uint32_t *m, uint32_t m0i, uint32_t *tmp, size_t twlen);
uint32_t br_i62_modpow_opt(uint32_t *x31, const unsigned char *e, size_t elen, const uint32_t *m31, uint32_t m0i31, uint64_t *tmp, size_t twlen)
{
  size_t mwlen;
  mwlen = (m31[0] + 63) >> 5;
  if (twlen < mwlen)
  {
    return 0;
  }
  return br_i31_modpow_opt(x31, e, elen, m31, m0i31, (uint32_t *) tmp, twlen << 1);
}

