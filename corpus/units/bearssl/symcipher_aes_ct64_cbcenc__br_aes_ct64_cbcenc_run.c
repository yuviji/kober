typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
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
  uint64_t skey[30];
  unsigned int num_rounds;
} br_aes_ct64_cbcenc_keys;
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

void br_range_dec32le(uint32_t *v, size_t num, const void *src);
void br_range_enc32le(void *dst, const uint32_t *v, size_t num);
void br_aes_ct64_ortho(uint64_t *q);
void br_aes_ct64_interleave_in(uint64_t *q0, uint64_t *q1, const uint32_t *w);
void br_aes_ct64_interleave_out(uint32_t *w, uint64_t q0, uint64_t q1);
void br_aes_ct64_bitslice_encrypt(unsigned int num_rounds, const uint64_t *skey, uint64_t *q);
void br_aes_ct64_skey_expand(uint64_t *skey, unsigned int num_rounds, const uint64_t *comp_skey);
void br_aes_ct64_cbcenc_run(const br_aes_ct64_cbcenc_keys *ctx, void *iv, void *data, size_t len)
{
  unsigned char *buf;
  uint64_t sk_exp[120];
  uint32_t ivw[4];
  br_aes_ct64_skey_expand(sk_exp, ctx->num_rounds, ctx->skey);
  br_range_dec32le(ivw, 4, iv);
  buf = data;
  while (len > 0)
  {
    uint32_t w[4];
    uint64_t q[8];
    w[0] = ivw[0] ^ br_dec32le(buf);
    w[1] = ivw[1] ^ br_dec32le(buf + 4);
    w[2] = ivw[2] ^ br_dec32le(buf + 8);
    w[3] = ivw[3] ^ br_dec32le(buf + 12);
    br_aes_ct64_interleave_in(&q[0], &q[4], w);
    br_aes_ct64_ortho(q);
    br_aes_ct64_bitslice_encrypt(ctx->num_rounds, sk_exp, q);
    br_aes_ct64_ortho(q);
    br_aes_ct64_interleave_out(w, q[0], q[4]);
    memcpy(ivw, w, sizeof(w));
    br_enc32le(buf, w[0]);
    br_enc32le(buf + 4, w[1]);
    br_enc32le(buf + 8, w[2]);
    br_enc32le(buf + 12, w[3]);
    buf += 16;
    len -= 16;
  }

  br_range_enc32le(iv, ivw, 4);
}

