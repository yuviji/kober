typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef struct br_block_ctrcbc_class_ br_block_ctrcbc_class;
struct br_block_ctrcbc_class_
{
  size_t context_size;
  unsigned int block_size;
  unsigned int log_block_size;
  void (*init)(const br_block_ctrcbc_class **ctx, const void *key, size_t key_len);
  void (*encrypt)(const br_block_ctrcbc_class * const *ctx, void *ctr, void *cbcmac, void *data, size_t len);
  void (*decrypt)(const br_block_ctrcbc_class * const *ctx, void *ctr, void *cbcmac, void *data, size_t len);
  void (*ctr)(const br_block_ctrcbc_class * const *ctx, void *ctr, void *data, size_t len);
  void (*mac)(const br_block_ctrcbc_class * const *ctx, void *cbcmac, const void *data, size_t len);
};
typedef struct 
{
  const br_block_ctrcbc_class *vtable;
  uint64_t skey[30];
  unsigned int num_rounds;
} br_aes_ct64_ctrcbc_keys;
inline static void br_enc32be(void *dst, uint32_t x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) (x >> 24);
  buf[1] = (unsigned char) (x >> 16);
  buf[2] = (unsigned char) (x >> 8);
  buf[3] = (unsigned char) x;
}

inline static uint32_t br_dec32be(const void *src)
{
  const unsigned char *buf;
  buf = src;
  return (((((uint32_t) buf[0]) << 24) | (((uint32_t) buf[1]) << 16)) | (((uint32_t) buf[2]) << 8)) | ((uint32_t) buf[3]);
}

void br_range_enc32le(void *dst, const uint32_t *v, size_t num);
inline static uint32_t br_swap32(uint32_t x)
{
  x = ((x & ((uint32_t) 0x00FF00FF)) << 8) | ((x >> 8) & ((uint32_t) 0x00FF00FF));
  return (x << 16) | (x >> 16);
}

void br_aes_ct64_ortho(uint64_t *q);
void br_aes_ct64_interleave_in(uint64_t *q0, uint64_t *q1, const uint32_t *w);
void br_aes_ct64_interleave_out(uint32_t *w, uint64_t q0, uint64_t q1);
void br_aes_ct64_bitslice_encrypt(unsigned int num_rounds, const uint64_t *skey, uint64_t *q);
void br_aes_ct64_skey_expand(uint64_t *skey, unsigned int num_rounds, const uint64_t *comp_skey);
static void xorbuf(void *dst, const void *src, size_t len)
{
  unsigned char *d;
  const unsigned char *s;
  d = dst;
  s = src;
  while ((len--) > 0)
  {
    *(d++) ^= *(s++);
  }

}

void br_aes_ct64_ctrcbc_ctr(const br_aes_ct64_ctrcbc_keys *ctx, void *ctr, void *data, size_t len)
{
  unsigned char *buf;
  unsigned char *ivbuf;
  uint32_t iv0;
  uint32_t iv1;
  uint32_t iv2;
  uint32_t iv3;
  uint64_t sk_exp[120];
  br_aes_ct64_skey_expand(sk_exp, ctx->num_rounds, ctx->skey);
  ivbuf = ctr;
  iv0 = br_dec32be(ivbuf + 0);
  iv1 = br_dec32be(ivbuf + 4);
  iv2 = br_dec32be(ivbuf + 8);
  iv3 = br_dec32be(ivbuf + 12);
  buf = data;
  while (len > 0)
  {
    uint64_t q[8];
    uint32_t w[16];
    unsigned char tmp[64];
    int i;
    int j;
    j = (len >= 64) ? (16) : ((int) (len >> 2));
    for (i = 0; i < j; i += 4)
    {
      uint32_t carry;
      w[i + 0] = br_swap32(iv0);
      w[i + 1] = br_swap32(iv1);
      w[i + 2] = br_swap32(iv2);
      w[i + 3] = br_swap32(iv3);
      iv3++;
      carry = (~(iv3 | (-iv3))) >> 31;
      iv2 += carry;
      carry &= -((~(iv2 | (-iv2))) >> 31);
      iv1 += carry;
      carry &= -((~(iv1 | (-iv1))) >> 31);
      iv0 += carry;
    }

    memset(w + i, 0, (16 - i) * (sizeof(uint32_t)));
    for (i = 0; i < 4; i++)
    {
      br_aes_ct64_interleave_in(&q[i], &q[i + 4], w + (i << 2));
    }

    br_aes_ct64_ortho(q);
    br_aes_ct64_bitslice_encrypt(ctx->num_rounds, sk_exp, q);
    br_aes_ct64_ortho(q);
    for (i = 0; i < 4; i++)
    {
      br_aes_ct64_interleave_out(w + (i << 2), q[i], q[i + 4]);
    }

    br_range_enc32le(tmp, w, 16);
    if (len <= 64)
    {
      xorbuf(buf, tmp, len);
      break;
    }
    xorbuf(buf, tmp, 64);
    buf += 64;
    len -= 64;
  }

  br_enc32be(ivbuf + 0, iv0);
  br_enc32be(ivbuf + 4, iv1);
  br_enc32be(ivbuf + 8, iv2);
  br_enc32be(ivbuf + 12, iv3);
}

