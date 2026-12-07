typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned int uint32_t;
typedef struct br_block_cbcdec_class_ br_block_cbcdec_class;
struct br_block_cbcdec_class_
{
  size_t context_size;
  unsigned int block_size;
  unsigned int log_block_size;
  void (*init)(const br_block_cbcdec_class **ctx, const void *key, size_t key_len);
  void (*run)(const br_block_cbcdec_class * const *ctx, void *iv, void *data, size_t len);
};
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_big_cbcdec_keys;
void br_aes_big_decrypt(unsigned int num_rounds, const uint32_t *skey, void *data);
void br_aes_big_cbcdec_run(const br_aes_big_cbcdec_keys *ctx, void *iv, void *data, size_t len)
{
  unsigned char *buf;
  unsigned char *ivbuf;
  ivbuf = iv;
  buf = data;
  while (len > 0)
  {
    unsigned char tmp[16];
    int i;
    memcpy(tmp, buf, 16);
    br_aes_big_decrypt(ctx->num_rounds, ctx->skey, buf);
    for (i = 0; i < 16; i++)
    {
      buf[i] ^= ivbuf[i];
    }

    memcpy(ivbuf, tmp, 16);
    buf += 16;
    len -= 16;
  }

}

