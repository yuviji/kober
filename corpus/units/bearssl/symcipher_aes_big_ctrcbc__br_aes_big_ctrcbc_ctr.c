typedef unsigned long size_t;
typedef unsigned int uint32_t;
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
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_big_ctrcbc_keys;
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

void br_aes_big_encrypt(unsigned int num_rounds, const uint32_t *skey, void *data);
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

void br_aes_big_ctrcbc_ctr(const br_aes_big_ctrcbc_keys *ctx, void *ctr, void *data, size_t len)
{
  unsigned char *buf;
  unsigned char *bctr;
  uint32_t cc0;
  uint32_t cc1;
  uint32_t cc2;
  uint32_t cc3;
  buf = data;
  bctr = ctr;
  cc3 = br_dec32be(bctr + 0);
  cc2 = br_dec32be(bctr + 4);
  cc1 = br_dec32be(bctr + 8);
  cc0 = br_dec32be(bctr + 12);
  while (len > 0)
  {
    unsigned char tmp[16];
    uint32_t carry;
    br_enc32be(tmp + 0, cc3);
    br_enc32be(tmp + 4, cc2);
    br_enc32be(tmp + 8, cc1);
    br_enc32be(tmp + 12, cc0);
    br_aes_big_encrypt(ctx->num_rounds, ctx->skey, tmp);
    xorbuf(buf, tmp, 16);
    buf += 16;
    len -= 16;
    cc0++;
    carry = (~(cc0 | (-cc0))) >> 31;
    cc1 += carry;
    carry &= (~(cc1 | (-cc1))) >> 31;
    cc2 += carry;
    carry &= (~(cc2 | (-cc2))) >> 31;
    cc3 += carry;
  }

  br_enc32be(bctr + 0, cc3);
  br_enc32be(bctr + 4, cc2);
  br_enc32be(bctr + 8, cc1);
  br_enc32be(bctr + 12, cc0);
}

