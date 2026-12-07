typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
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
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_big_ctr_keys;
typedef struct 
{
  const br_block_ctr_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_small_ctr_keys;
typedef struct 
{
  const br_block_ctr_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_ct_ctr_keys;
typedef struct 
{
  const br_block_ctr_class *vtable;
  uint64_t skey[30];
  unsigned int num_rounds;
} br_aes_ct64_ctr_keys;
typedef struct 
{
  const br_block_ctr_class *vtable;
  union 
  {
    unsigned char skni[16 * 15];
  } skey;
  unsigned int num_rounds;
} br_aes_x86ni_ctr_keys;
typedef struct 
{
  const br_block_ctr_class *vtable;
  union 
  {
    unsigned char skni[16 * 15];
  } skey;
  unsigned int num_rounds;
} br_aes_pwr8_ctr_keys;
typedef union 
{
  const br_block_ctr_class *vtable;
  br_aes_big_ctr_keys c_big;
  br_aes_small_ctr_keys c_small;
  br_aes_ct_ctr_keys c_ct;
  br_aes_ct64_ctr_keys c_ct64;
  br_aes_x86ni_ctr_keys c_x86ni;
  br_aes_pwr8_ctr_keys c_pwr8;
} br_aes_gen_ctr_keys;
typedef struct br_prng_class_ br_prng_class;
struct br_prng_class_
{
  size_t context_size;
  void (*init)(const br_prng_class **ctx, const void *params, const void *seed, size_t seed_len);
  void (*generate)(const br_prng_class **ctx, void *out, size_t len);
  void (*update)(const br_prng_class **ctx, const void *seed, size_t seed_len);
};
typedef struct 
{
  const br_prng_class *vtable;
  br_aes_gen_ctr_keys sk;
  uint32_t cc;
} br_aesctr_drbg_context;
inline static uint32_t br_dec32be(const void *src)
{
  const unsigned char *buf;
  buf = src;
  return (((((uint32_t) buf[0]) << 24) | (((uint32_t) buf[1]) << 16)) | (((uint32_t) buf[2]) << 8)) | ((uint32_t) buf[3]);
}

void br_aesctr_drbg_update(br_aesctr_drbg_context *ctx, const void *seed, size_t len)
{
  unsigned char s[16];
  unsigned char iv[12];
  unsigned char G[16];
  unsigned char H[16];
  int first;
  memset(iv, 0xFF, sizeof(iv));
  memset(s, 0, 16);
  ctx->sk.vtable->run(&ctx->sk.vtable, iv, 0xFFFFFFFF, s, 16);
  memset(G, 0xB6, sizeof(G));
  memset(H, 0x5A, sizeof(H));
  first = 1;
  for (;;)
  {
    unsigned char tmp[32];
    unsigned char newG[16];
    memcpy(tmp, H, 16);
    if (first)
    {
      memcpy(tmp + 16, s, 16);
      first = 0;
    }
    else
    {
      size_t clen;
      if (len == 0)
      {
        break;
      }
      clen = (len < 16) ? (len) : (16);
      memcpy(tmp + 16, seed, clen);
      memset((tmp + 16) + clen, 0, 16 - clen);
      seed = ((const unsigned char *) seed) + clen;
      len -= clen;
    }
    ctx->sk.vtable->init(&ctx->sk.vtable, tmp, 32);
    memcpy(iv, G, 12);
    memcpy(newG, G, 16);
    ctx->sk.vtable->run(&ctx->sk.vtable, iv, br_dec32be(G + 12), newG, 16);
    iv[0] ^= 0x01;
    memcpy(H, G, 16);
    H[0] ^= 0x01;
    ctx->sk.vtable->run(&ctx->sk.vtable, iv, br_dec32be(G + 12), H, 16);
    memcpy(G, newG, 16);
  }

  ctx->sk.vtable->init(&ctx->sk.vtable, H, 16);
  ctx->cc = 0;
}

