typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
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
  uint32_t skey[96];
  unsigned int num_rounds;
} br_des_tab_cbcenc_keys;
void br_des_tab_process_block(unsigned int num_rounds, const uint32_t *skey, void *block);
void br_des_tab_cbcenc_run(const br_des_tab_cbcenc_keys *ctx, void *iv, void *data, size_t len)
{
  unsigned char *buf;
  unsigned char *ivbuf;
  ivbuf = iv;
  buf = data;
  while (len > 0)
  {
    int i;
    for (i = 0; i < 8; i++)
    {
      buf[i] ^= ivbuf[i];
    }

    br_des_tab_process_block(ctx->num_rounds, ctx->skey, buf);
    memcpy(ivbuf, buf, 8);
    buf += 8;
    len -= 8;
  }

}

