typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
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
  uint64_t skey[30];
  unsigned int num_rounds;
} br_aes_ct64_ctr_keys;
void br_range_dec32le(uint32_t *v, size_t num, const void *src);
void br_range_enc32le(void *dst, const uint32_t *v, size_t num);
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

uint32_t br_aes_ct64_ctr_run(const br_aes_ct64_ctr_keys *ctx, const void *iv, uint32_t cc, void *data, size_t len)
{
  unsigned char *buf;
  uint32_t ivw[16];
  uint64_t sk_exp[120];
  br_aes_ct64_skey_expand(sk_exp, ctx->num_rounds, ctx->skey);
  br_range_dec32le(ivw, 3, iv);
  memcpy(ivw + 4, ivw, 3 * (sizeof(uint32_t)));
  memcpy(ivw + 8, ivw, 3 * (sizeof(uint32_t)));
  memcpy(ivw + 12, ivw, 3 * (sizeof(uint32_t)));
  buf = data;
  while (len > 0)
  {
    uint64_t q[8];
    uint32_t w[16];
    unsigned char tmp[64];
    int i;
    memcpy(w, ivw, sizeof(ivw));
    w[3] = br_swap32(cc);
    w[7] = br_swap32(cc + 1);
    w[11] = br_swap32(cc + 2);
    w[15] = br_swap32(cc + 3);
    for (i = 0; i < 4; i++)
    {
      br_aes_ct64_interleave_in(&q[i], &q[i + 4], w + (i << 2));
    }

    br_aes_ct64_ortho(q);
    br_aes_ct64_bitslice_encrypt(ctx->num_rounds, sk_exp, q);
    br_aes_ct64_ortho(q);
    for (i = 0; i < 4; i++)
    {
      br_aes_ct64_interleave_out(w + (i << 2), q[i], q[i + 4]);
    }

    br_range_enc32le(tmp, w, 16);
    if (len <= 64)
    {
      xorbuf(buf, tmp, len);
      cc += ((uint32_t) len) >> 4;
      break;
    }
    xorbuf(buf, tmp, 64);
    buf += 64;
    len -= 64;
    cc += 4;
  }

  return cc;
}

