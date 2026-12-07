typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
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
  uint64_t skey[30];
  unsigned int num_rounds;
} br_aes_ct64_cbcdec_keys;
void br_range_dec32le(uint32_t *v, size_t num, const void *src);
void br_range_enc32le(void *dst, const uint32_t *v, size_t num);
void br_aes_ct64_ortho(uint64_t *q);
void br_aes_ct64_interleave_in(uint64_t *q0, uint64_t *q1, const uint32_t *w);
void br_aes_ct64_interleave_out(uint32_t *w, uint64_t q0, uint64_t q1);
void br_aes_ct64_bitslice_decrypt(unsigned int num_rounds, const uint64_t *skey, uint64_t *q);
void br_aes_ct64_skey_expand(uint64_t *skey, unsigned int num_rounds, const uint64_t *comp_skey);
void br_aes_ct64_cbcdec_run(const br_aes_ct64_cbcdec_keys *ctx, void *iv, void *data, size_t len)
{
  unsigned char *buf;
  uint64_t sk_exp[120];
  uint32_t ivw[4];
  br_aes_ct64_skey_expand(sk_exp, ctx->num_rounds, ctx->skey);
  br_range_dec32le(ivw, 4, iv);
  buf = data;
  while (len > 0)
  {
    uint64_t q[8];
    uint32_t w1[16];
    uint32_t w2[16];
    int i;
    if (len >= 64)
    {
      br_range_dec32le(w1, 16, buf);
    }
    else
    {
      br_range_dec32le(w1, len >> 2, buf);
    }
    for (i = 0; i < 4; i++)
    {
      br_aes_ct64_interleave_in(&q[i], &q[i + 4], w1 + (i << 2));
    }

    br_aes_ct64_ortho(q);
    br_aes_ct64_bitslice_decrypt(ctx->num_rounds, sk_exp, q);
    br_aes_ct64_ortho(q);
    for (i = 0; i < 4; i++)
    {
      br_aes_ct64_interleave_out(w2 + (i << 2), q[i], q[i + 4]);
    }

    for (i = 0; i < 4; i++)
    {
      w2[i] ^= ivw[i];
    }

    if (len >= 64)
    {
      for (i = 4; i < 16; i++)
      {
        w2[i] ^= w1[i - 4];
      }

      memcpy(ivw, w1 + 12, sizeof(ivw));
      br_range_enc32le(buf, w2, 16);
    }
    else
    {
      int j;
      j = (int) (len >> 2);
      for (i = 4; i < j; i++)
      {
        w2[i] ^= w1[i - 4];
      }

      memcpy(ivw, (w1 + j) - 4, sizeof(ivw));
      br_range_enc32le(buf, w2, j);
      break;
    }
    buf += 64;
    len -= 64;
  }

  br_range_enc32le(iv, ivw, 4);
}

