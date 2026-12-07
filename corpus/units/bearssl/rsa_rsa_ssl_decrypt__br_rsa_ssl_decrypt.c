typedef unsigned long size_t;
void *memmove(void *, const void *, size_t);
typedef unsigned int uint32_t;
typedef struct 
{
  uint32_t n_bitlen;
  unsigned char *p;
  size_t plen;
  unsigned char *q;
  size_t qlen;
  unsigned char *dp;
  size_t dplen;
  unsigned char *dq;
  size_t dqlen;
  unsigned char *iq;
  size_t iqlen;
} br_rsa_private_key;
typedef uint32_t (*br_rsa_private)(unsigned char *x, const br_rsa_private_key *sk);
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

uint32_t br_rsa_ssl_decrypt(br_rsa_private core, const br_rsa_private_key *sk, unsigned char *data, size_t len)
{
  uint32_t x;
  size_t u;
  if ((len < 59) || (len != ((sk->n_bitlen + 7) >> 3)))
  {
    return 0;
  }
  x = core(data, sk);
  x &= EQ(data[0], 0x00);
  x &= EQ(data[1], 0x02);
  for (u = 2; u < (len - 49); u++)
  {
    x &= NEQ(data[u], 0);
  }

  x &= EQ(data[len - 49], 0x00);
  memmove(data, (data + len) - 48, 48);
  return x;
}

