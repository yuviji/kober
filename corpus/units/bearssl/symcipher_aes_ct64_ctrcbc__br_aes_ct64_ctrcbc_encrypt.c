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
inline static void br_enc32le(void *dst, uint32_t x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) x;
  buf[1] = (unsigned char) (x >> 8);
  buf[2] = (unsigned char) (x >> 16);
  buf[3] = (unsigned char) (x >> 24);
}

inline static void br_enc32be(void *dst, uint32_t x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) (x >> 24);
  buf[1] = (unsigned char) (x >> 16);
  buf[2] = (unsigned char) (x >> 8);
  buf[3] = (unsigned char) x;
}

inline static uint32_t br_dec32le(const void *src)
{
  const unsigned char *buf;
  buf = src;
  return ((((uint32_t) buf[0]) | (((uint32_t) buf[1]) << 8)) | (((uint32_t) buf[2]) << 16)) | (((uint32_t) buf[3]) << 24);
}

inline static uint32_t br_dec32be(const void *src)
{
  const unsigned char *buf;
  buf = src;
  return (((((uint32_t) buf[0]) << 24) | (((uint32_t) buf[1]) << 16)) | (((uint32_t) buf[2]) << 8)) | ((uint32_t) buf[3]);
}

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
void br_aes_ct64_ctrcbc_encrypt(const br_aes_ct64_ctrcbc_keys *ctx, void *ctr, void *cbcmac, void *data, size_t len)
{
  unsigned char *buf;
  unsigned char *ivbuf;
  uint32_t iv0;
  uint32_t iv1;
  uint32_t iv2;
  uint32_t iv3;
  uint32_t cm0;
  uint32_t cm1;
  uint32_t cm2;
  uint32_t cm3;
  uint64_t sk_exp[120];
  uint64_t q[8];
  int first_iter;
  br_aes_ct64_skey_expand(sk_exp, ctx->num_rounds, ctx->skey);
  ivbuf = ctr;
  iv0 = br_dec32be(ivbuf + 0);
  iv1 = br_dec32be(ivbuf + 4);
  iv2 = br_dec32be(ivbuf + 8);
  iv3 = br_dec32be(ivbuf + 12);
  cm0 = br_dec32le(((unsigned char *) cbcmac) + 0);
  cm1 = br_dec32le(((unsigned char *) cbcmac) + 4);
  cm2 = br_dec32le(((unsigned char *) cbcmac) + 8);
  cm3 = br_dec32le(((unsigned char *) cbcmac) + 12);
  buf = data;
  first_iter = 1;
  memset(q, 0, sizeof(q));
  while (len > 0)
  {
    uint32_t w[8];
    uint32_t carry;
    w[0] = br_swap32(iv0);
    w[1] = br_swap32(iv1);
    w[2] = br_swap32(iv2);
    w[3] = br_swap32(iv3);
    iv3++;
    carry = (~(iv3 | (-iv3))) >> 31;
    iv2 += carry;
    carry &= -((~(iv2 | (-iv2))) >> 31);
    iv1 += carry;
    carry &= -((~(iv1 | (-iv1))) >> 31);
    iv0 += carry;
    w[4] = cm0;
    w[5] = cm1;
    w[6] = cm2;
    w[7] = cm3;
    br_aes_ct64_interleave_in(&q[0], &q[4], w);
    br_aes_ct64_interleave_in(&q[1], &q[5], w + 4);
    br_aes_ct64_ortho(q);
    br_aes_ct64_bitslice_encrypt(ctx->num_rounds, sk_exp, q);
    br_aes_ct64_ortho(q);
    br_aes_ct64_interleave_out(w, q[0], q[4]);
    br_aes_ct64_interleave_out(w + 4, q[1], q[5]);
    w[0] ^= br_dec32le(buf + 0);
    w[1] ^= br_dec32le(buf + 4);
    w[2] ^= br_dec32le(buf + 8);
    w[3] ^= br_dec32le(buf + 12);
    br_enc32le(buf + 0, w[0]);
    br_enc32le(buf + 4, w[1]);
    br_enc32le(buf + 8, w[2]);
    br_enc32le(buf + 12, w[3]);
    buf += 16;
    len -= 16;
    if (first_iter)
    {
      first_iter = 0;
      cm0 ^= w[0];
      cm1 ^= w[1];
      cm2 ^= w[2];
      cm3 ^= w[3];
    }
    else
    {
      cm0 = w[0] ^ w[4];
      cm1 = w[1] ^ w[5];
      cm2 = w[2] ^ w[6];
      cm3 = w[3] ^ w[7];
    }
    if (len == 0)
    {
      w[0] = cm0;
      w[1] = cm1;
      w[2] = cm2;
      w[3] = cm3;
      br_aes_ct64_interleave_in(&q[0], &q[4], w);
      br_aes_ct64_ortho(q);
      br_aes_ct64_bitslice_encrypt(ctx->num_rounds, sk_exp, q);
      br_aes_ct64_ortho(q);
      br_aes_ct64_interleave_out(w, q[0], q[4]);
      cm0 = w[0];
      cm1 = w[1];
      cm2 = w[2];
      cm3 = w[3];
      break;
    }
  }

  br_enc32be(ivbuf + 0, iv0);
  br_enc32be(ivbuf + 4, iv1);
  br_enc32be(ivbuf + 8, iv2);
  br_enc32be(ivbuf + 12, iv3);
  br_enc32le(((unsigned char *) cbcmac) + 0, cm0);
  br_enc32le(((unsigned char *) cbcmac) + 4, cm1);
  br_enc32le(((unsigned char *) cbcmac) + 8, cm2);
  br_enc32le(((unsigned char *) cbcmac) + 12, cm3);
}

