typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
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
} br_aes_big_ctr_keys;
inline static void br_enc32be(void *dst, uint32_t x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) (x >> 24);
  buf[1] = (unsigned char) (x >> 16);
  buf[2] = (unsigned char) (x >> 8);
  buf[3] = (unsigned char) x;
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

uint32_t br_aes_big_ctr_run(const br_aes_big_ctr_keys *ctx, const void *iv, uint32_t cc, void *data, size_t len)
{
  unsigned char *buf;
  buf = data;
  while (len > 0)
  {
    unsigned char tmp[16];
    memcpy(tmp, iv, 12);
    br_enc32be(tmp + 12, cc++);
    br_aes_big_encrypt(ctx->num_rounds, ctx->skey, tmp);
    if (len <= 16)
    {
      xorbuf(buf, tmp, len);
      break;
    }
    xorbuf(buf, tmp, 16);
    buf += 16;
    len -= 16;
  }

  return cc;
}

