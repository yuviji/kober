typedef unsigned long size_t;
typedef unsigned int uint32_t;
typedef struct br_block_ctr_class_ br_block_ctr_class;
struct br_block_ctr_class_
{
  size_t context_size;
  unsigned int block_size;
  unsigned int log_block_size;
  void (*init)(const br_block_ctr_class **ctx, const void *key, size_t key_len);
  uint32_t (*run)(const br_block_ctr_class * const *ctx, const void *iv, uint32_t cc, void *data, size_t len);
};
typedef struct 
{
  const br_block_ctr_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_ct_ctr_keys;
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

inline static uint32_t br_swap32(uint32_t x)
{
  x = ((x & ((uint32_t) 0x00FF00FF)) << 8) | ((x >> 8) & ((uint32_t) 0x00FF00FF));
  return (x << 16) | (x >> 16);
}

void br_aes_ct_ortho(uint32_t *q);
void br_aes_ct_bitslice_encrypt(unsigned int num_rounds, const uint32_t *skey, uint32_t *q);
void br_aes_ct_skey_expand(uint32_t *skey, unsigned int num_rounds, const uint32_t *comp_skey);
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

uint32_t br_aes_ct_ctr_run(const br_aes_ct_ctr_keys *ctx, const void *iv, uint32_t cc, void *data, size_t len)
{
  unsigned char *buf;
  const unsigned char *ivbuf;
  uint32_t iv0;
  uint32_t iv1;
  uint32_t iv2;
  uint32_t sk_exp[120];
  br_aes_ct_skey_expand(sk_exp, ctx->num_rounds, ctx->skey);
  ivbuf = iv;
  iv0 = br_dec32le(ivbuf);
  iv1 = br_dec32le(ivbuf + 4);
  iv2 = br_dec32le(ivbuf + 8);
  buf = data;
  while (len > 0)
  {
    uint32_t q[8];
    unsigned char tmp[32];
    q[0] = (q[1] = iv0);
    q[2] = (q[3] = iv1);
    q[4] = (q[5] = iv2);
    q[6] = br_swap32(cc);
    q[7] = br_swap32(cc + 1);
    br_aes_ct_ortho(q);
    br_aes_ct_bitslice_encrypt(ctx->num_rounds, sk_exp, q);
    br_aes_ct_ortho(q);
    br_enc32le(tmp, q[0]);
    br_enc32le(tmp + 4, q[2]);
    br_enc32le(tmp + 8, q[4]);
    br_enc32le(tmp + 12, q[6]);
    br_enc32le(tmp + 16, q[1]);
    br_enc32le(tmp + 20, q[3]);
    br_enc32le(tmp + 24, q[5]);
    br_enc32le(tmp + 28, q[7]);
    if (len <= 32)
    {
      xorbuf(buf, tmp, len);
      cc++;
      if (len > 16)
      {
        cc++;
      }
      break;
    }
    xorbuf(buf, tmp, 32);
    buf += 32;
    len -= 32;
    cc += 2;
  }

  return cc;
}

