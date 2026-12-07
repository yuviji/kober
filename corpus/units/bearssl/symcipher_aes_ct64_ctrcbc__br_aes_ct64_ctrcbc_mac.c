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

inline static uint32_t br_dec32le(const void *src)
{
  const unsigned char *buf;
  buf = src;
  return ((((uint32_t) buf[0]) | (((uint32_t) buf[1]) << 8)) | (((uint32_t) buf[2]) << 16)) | (((uint32_t) buf[3]) << 24);
}

void br_aes_ct64_ortho(uint64_t *q);
void br_aes_ct64_interleave_in(uint64_t *q0, uint64_t *q1, const uint32_t *w);
void br_aes_ct64_interleave_out(uint32_t *w, uint64_t q0, uint64_t q1);
void br_aes_ct64_bitslice_encrypt(unsigned int num_rounds, const uint64_t *skey, uint64_t *q);
void br_aes_ct64_skey_expand(uint64_t *skey, unsigned int num_rounds, const uint64_t *comp_skey);
void br_aes_ct64_ctrcbc_mac(const br_aes_ct64_ctrcbc_keys *ctx, void *cbcmac, const void *data, size_t len)
{
  const unsigned char *buf;
  uint32_t cm0;
  uint32_t cm1;
  uint32_t cm2;
  uint32_t cm3;
  uint64_t q[8];
  uint64_t sk_exp[120];
  br_aes_ct64_skey_expand(sk_exp, ctx->num_rounds, ctx->skey);
  cm0 = br_dec32le(((unsigned char *) cbcmac) + 0);
  cm1 = br_dec32le(((unsigned char *) cbcmac) + 4);
  cm2 = br_dec32le(((unsigned char *) cbcmac) + 8);
  cm3 = br_dec32le(((unsigned char *) cbcmac) + 12);
  buf = data;
  memset(q, 0, sizeof(q));
  while (len > 0)
  {
    uint32_t w[4];
    w[0] = cm0 ^ br_dec32le(buf + 0);
    w[1] = cm1 ^ br_dec32le(buf + 4);
    w[2] = cm2 ^ br_dec32le(buf + 8);
    w[3] = cm3 ^ br_dec32le(buf + 12);
    br_aes_ct64_interleave_in(&q[0], &q[4], w);
    br_aes_ct64_ortho(q);
    br_aes_ct64_bitslice_encrypt(ctx->num_rounds, sk_exp, q);
    br_aes_ct64_ortho(q);
    br_aes_ct64_interleave_out(w, q[0], q[4]);
    cm0 = w[0];
    cm1 = w[1];
    cm2 = w[2];
    cm3 = w[3];
    buf += 16;
    len -= 16;
  }

  br_enc32le(((unsigned char *) cbcmac) + 0, cm0);
  br_enc32le(((unsigned char *) cbcmac) + 4, cm1);
  br_enc32le(((unsigned char *) cbcmac) + 8, cm2);
  br_enc32le(((unsigned char *) cbcmac) + 12, cm3);
}

