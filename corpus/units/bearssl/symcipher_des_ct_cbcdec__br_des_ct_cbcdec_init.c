typedef unsigned long size_t;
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
  uint32_t skey[96];
  unsigned int num_rounds;
} br_des_ct_cbcdec_keys;
extern const br_block_cbcdec_class br_des_ct_cbcdec_vtable;
void br_des_ct_cbcdec_run(const br_des_ct_cbcdec_keys *ctx, void *iv, void *data, size_t len);
void br_des_rev_skey(uint32_t *skey);
unsigned int br_des_ct_keysched(uint32_t *skey, const void *key, size_t key_len);
void br_des_ct_cbcdec_init(br_des_ct_cbcdec_keys *ctx, const void *key, size_t len)
{
  ctx->vtable = &br_des_ct_cbcdec_vtable;
  ctx->num_rounds = br_des_ct_keysched(ctx->skey, key, len);
  if (len == 8)
  {
    br_des_rev_skey(ctx->skey);
  }
  else
  {
    int i;
    for (i = 0; i < 48; i += 2)
    {
      uint32_t t;
      t = ctx->skey[i];
      ctx->skey[i] = ctx->skey[94 - i];
      ctx->skey[94 - i] = t;
      t = ctx->skey[i + 1];
      ctx->skey[i + 1] = ctx->skey[95 - i];
      ctx->skey[95 - i] = t;
    }

  }
}

const br_block_cbcdec_class br_des_ct_cbcdec_vtable = {sizeof(br_des_ct_cbcdec_keys), 8, 3, (void (*)(const br_block_cbcdec_class **, const void *, size_t)) (&br_des_ct_cbcdec_init), (void (*)(const br_block_cbcdec_class * const *, void *, void *, size_t)) (&br_des_ct_cbcdec_run)};
