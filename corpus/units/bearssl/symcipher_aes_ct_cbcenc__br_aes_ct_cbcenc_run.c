typedef unsigned long size_t;
typedef unsigned int uint32_t;
typedef struct br_block_cbcenc_class_ br_block_cbcenc_class;
struct br_block_cbcenc_class_
{
  size_t context_size;
  unsigned int block_size;
  unsigned int log_block_size;
  void (*init)(const br_block_cbcenc_class **ctx, const void *key, size_t key_len);
  void (*run)(const br_block_cbcenc_class * const *ctx, void *iv, void *data, size_t len);
};
typedef struct 
{
  const br_block_cbcenc_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_ct_cbcenc_keys;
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

void br_aes_ct_ortho(uint32_t *q);
void br_aes_ct_bitslice_encrypt(unsigned int num_rounds, const uint32_t *skey, uint32_t *q);
void br_aes_ct_skey_expand(uint32_t *skey, unsigned int num_rounds, const uint32_t *comp_skey);
void br_aes_ct_cbcenc_run(const br_aes_ct_cbcenc_keys *ctx, void *iv, void *data, size_t len)
{
  unsigned char *buf;
  unsigned char *ivbuf;
  uint32_t q[8];
  uint32_t iv0;
  uint32_t iv1;
  uint32_t iv2;
  uint32_t iv3;
  uint32_t sk_exp[120];
  q[1] = 0;
  q[3] = 0;
  q[5] = 0;
  q[7] = 0;
  br_aes_ct_skey_expand(sk_exp, ctx->num_rounds, ctx->skey);
  ivbuf = iv;
  iv0 = br_dec32le(ivbuf);
  iv1 = br_dec32le(ivbuf + 4);
  iv2 = br_dec32le(ivbuf + 8);
  iv3 = br_dec32le(ivbuf + 12);
  buf = data;
  while (len > 0)
  {
    q[0] = iv0 ^ br_dec32le(buf);
    q[2] = iv1 ^ br_dec32le(buf + 4);
    q[4] = iv2 ^ br_dec32le(buf + 8);
    q[6] = iv3 ^ br_dec32le(buf + 12);
    br_aes_ct_ortho(q);
    br_aes_ct_bitslice_encrypt(ctx->num_rounds, sk_exp, q);
    br_aes_ct_ortho(q);
    iv0 = q[0];
    iv1 = q[2];
    iv2 = q[4];
    iv3 = q[6];
    br_enc32le(buf, iv0);
    br_enc32le(buf + 4, iv1);
    br_enc32le(buf + 8, iv2);
    br_enc32le(buf + 12, iv3);
    buf += 16;
    len -= 16;
  }

  br_enc32le(ivbuf, iv0);
  br_enc32le(ivbuf + 4, iv1);
  br_enc32le(ivbuf + 8, iv2);
  br_enc32le(ivbuf + 12, iv3);
}

