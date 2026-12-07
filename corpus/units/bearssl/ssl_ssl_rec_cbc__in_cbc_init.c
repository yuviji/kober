typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef struct br_hash_class_ br_hash_class;
struct br_hash_class_
{
  size_t context_size;
  uint32_t desc;
  void (*init)(const br_hash_class **ctx);
  void (*update)(const br_hash_class **ctx, const void *data, size_t len);
  void (*out)(const br_hash_class * const *ctx, void *dst);
  uint64_t (*state)(const br_hash_class * const *ctx, void *dst);
  void (*set_state)(const br_hash_class **ctx, const void *stb, uint64_t count);
};
typedef struct 
{
  const br_hash_class *vtable;
  unsigned char buf[64];
  uint64_t count;
  uint32_t val[4];
} br_md5_context;
typedef struct 
{
  const br_hash_class *vtable;
  unsigned char buf[64];
  uint64_t count;
  uint32_t val[5];
} br_sha1_context;
typedef struct 
{
  const br_hash_class *vtable;
  unsigned char buf[64];
  uint64_t count;
  uint32_t val[8];
} br_sha224_context;
typedef br_sha224_context br_sha256_context;
typedef struct 
{
  const br_hash_class *vtable;
  unsigned char buf[128];
  uint64_t count;
  uint64_t val[8];
} br_sha384_context;
typedef br_sha384_context br_sha512_context;
typedef struct 
{
  const br_hash_class *vtable;
  unsigned char buf[64];
  uint64_t count;
  uint32_t val_md5[4];
  uint32_t val_sha1[5];
} br_md5sha1_context;
typedef union 
{
  const br_hash_class *vtable;
  br_md5_context md5;
  br_sha1_context sha1;
  br_sha224_context sha224;
  br_sha256_context sha256;
  br_sha384_context sha384;
  br_sha512_context sha512;
  br_md5sha1_context md5sha1;
} br_hash_compat_context;
typedef struct 
{
  const br_hash_class *dig_vtable;
  unsigned char ksi[64];
  unsigned char kso[64];
} br_hmac_key_context;
void br_hmac_key_init(br_hmac_key_context *kc, const br_hash_class *digest_vtable, const void *key, size_t key_len);
typedef struct 
{
  br_hash_compat_context dig;
  unsigned char kso[64];
  size_t out_len;
} br_hmac_context;
void br_hmac_init(br_hmac_context *ctx, const br_hmac_key_context *kc, size_t out_len);
void br_hmac_update(br_hmac_context *ctx, const void *data, size_t len);
size_t br_hmac_outCT(const br_hmac_context *ctx, const void *data, size_t len, size_t min_len, size_t max_len, void *out);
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
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_small_cbcdec_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_ct_cbcdec_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint64_t skey[30];
  unsigned int num_rounds;
} br_aes_ct64_cbcdec_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  union 
  {
    unsigned char skni[16 * 15];
  } skey;
  unsigned int num_rounds;
} br_aes_x86ni_cbcdec_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  union 
  {
    unsigned char skni[16 * 15];
  } skey;
  unsigned int num_rounds;
} br_aes_pwr8_cbcdec_keys;
typedef union 
{
  const br_block_cbcdec_class *vtable;
  br_aes_big_cbcdec_keys c_big;
  br_aes_small_cbcdec_keys c_small;
  br_aes_ct_cbcdec_keys c_ct;
  br_aes_ct64_cbcdec_keys c_ct64;
  br_aes_x86ni_cbcdec_keys c_x86ni;
  br_aes_pwr8_cbcdec_keys c_pwr8;
} br_aes_gen_cbcdec_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint32_t skey[96];
  unsigned int num_rounds;
} br_des_tab_cbcdec_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint32_t skey[96];
  unsigned int num_rounds;
} br_des_ct_cbcdec_keys;
typedef union 
{
  const br_block_cbcdec_class *vtable;
  br_des_tab_cbcdec_keys c_tab;
  br_des_ct_cbcdec_keys c_ct;
} br_des_gen_cbcdec_keys;
typedef struct br_sslrec_in_class_ br_sslrec_in_class;
struct br_sslrec_in_class_
{
  size_t context_size;
  int (*check_length)(const br_sslrec_in_class * const *ctx, size_t record_len);
  unsigned char *(*decrypt)(const br_sslrec_in_class **ctx, int record_type, unsigned int version, void *payload, size_t *len);
};
typedef struct br_sslrec_in_cbc_class_ br_sslrec_in_cbc_class;
struct br_sslrec_in_cbc_class_
{
  br_sslrec_in_class inner;
  void (*init)(const br_sslrec_in_cbc_class **ctx, const br_block_cbcdec_class *bc_impl, const void *bc_key, size_t bc_key_len, const br_hash_class *dig_impl, const void *mac_key, size_t mac_key_len, size_t mac_out_len, const void *iv);
};
typedef struct 
{
  const br_sslrec_in_cbc_class *vtable;
  uint64_t seq;
  union 
  {
    const br_block_cbcdec_class *vtable;
    br_aes_gen_cbcdec_keys aes;
    br_des_gen_cbcdec_keys des;
  } bc;
  br_hmac_key_context mac;
  size_t mac_len;
  unsigned char iv[16];
  int explicit_IV;
} br_sslrec_in_cbc_context;
extern const br_sslrec_in_cbc_class br_sslrec_in_cbc_vtable;
inline static void br_enc16be(void *dst, unsigned int x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) (x >> 8);
  buf[1] = (unsigned char) x;
}

inline static void br_enc32be(void *dst, uint32_t x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) (x >> 24);
  buf[1] = (unsigned char) (x >> 16);
  buf[2] = (unsigned char) (x >> 8);
  buf[3] = (unsigned char) x;
}

inline static void br_enc64be(void *dst, uint64_t x)
{
  unsigned char *buf;
  buf = dst;
  br_enc32be(buf, (uint32_t) (x >> 32));
  br_enc32be(buf + 4, (uint32_t) x);
}

inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

inline static uint32_t MUX(uint32_t ctl, uint32_t x, uint32_t y)
{
  return y ^ ((-ctl) & (x ^ y));
}

inline static uint32_t EQ(uint32_t x, uint32_t y)
{
  uint32_t q;
  q = x ^ y;
  return NOT((q | (-q)) >> 31);
}

inline static uint32_t GT(uint32_t x, uint32_t y)
{
  uint32_t z;
  z = y - x;
  return (z ^ ((x ^ y) & (x ^ z))) >> 31;
}

inline static uint32_t EQ0(int32_t x)
{
  uint32_t q;
  q = (uint32_t) x;
  return (~(q | (-q))) >> 31;
}

void in_cbc_init(br_sslrec_in_cbc_context *cc, const br_block_cbcdec_class *bc_impl, const void *bc_key, size_t bc_key_len, const br_hash_class *dig_impl, const void *mac_key, size_t mac_key_len, size_t mac_out_len, const void *iv)
{
  cc->vtable = &br_sslrec_in_cbc_vtable;
  cc->seq = 0;
  bc_impl->init(&cc->bc.vtable, bc_key, bc_key_len);
  br_hmac_key_init(&cc->mac, dig_impl, mac_key, mac_key_len);
  cc->mac_len = mac_out_len;
  if (iv == ((void *) 0))
  {
    memset(cc->iv, 0, sizeof(cc->iv));
    cc->explicit_IV = 1;
  }
  else
  {
    memcpy(cc->iv, iv, bc_impl->block_size);
    cc->explicit_IV = 0;
  }
}

static int cbc_check_length(const br_sslrec_in_cbc_context *cc, size_t rlen)
{
  size_t blen;
  size_t min_len;
  size_t max_len;
  blen = cc->bc.vtable->block_size;
  min_len = (blen + cc->mac_len) & (~(blen - 1));
  max_len = ((16384 + 256) + cc->mac_len) & (~(blen - 1));
  if (cc->explicit_IV)
  {
    min_len += blen;
    max_len += blen;
  }
  return (min_len <= rlen) && (rlen <= max_len);
}

static void cond_rotate(uint32_t ctl, unsigned char *buf, size_t len, size_t num)
{
  unsigned char tmp[64];
  size_t u;
  size_t v;
  for (u = 0, v = num; u < len; u++)
  {
    tmp[u] = MUX(ctl, buf[v], buf[u]);
    if ((++v) == len)
    {
      v = 0;
    }
  }

  memcpy(buf, tmp, len);
}

static unsigned char *cbc_decrypt(br_sslrec_in_cbc_context *cc, int record_type, unsigned int version, void *data, size_t *data_len)
{
  unsigned char *buf;
  uint32_t u;
  uint32_t v;
  uint32_t len;
  uint32_t blen;
  uint32_t min_len;
  uint32_t max_len;
  uint32_t good;
  uint32_t pad_len;
  uint32_t rot_count;
  uint32_t len_withmac;
  uint32_t len_nomac;
  unsigned char tmp1[64];
  unsigned char tmp2[64];
  int i;
  br_hmac_context hc;
  buf = data;
  len = *data_len;
  blen = cc->bc.vtable->block_size;
  cc->bc.vtable->run(&cc->bc.vtable, cc->iv, data, len);
  if (cc->explicit_IV)
  {
    buf += blen;
    len -= blen;
  }
  min_len = ((cc->mac_len + 256) < len) ? (len - 256) : (cc->mac_len);
  max_len = len - 1;
  pad_len = buf[max_len];
  good = NOT(GT(pad_len, (uint32_t) (max_len - min_len)));
  len = MUX(good, (uint32_t) (max_len - pad_len), min_len);
  for (u = min_len; u < max_len; u++)
  {
    good &= GT(len, u) | EQ(buf[u], pad_len);
  }

  len_withmac = (uint32_t) len;
  len_nomac = len_withmac - cc->mac_len;
  min_len -= cc->mac_len;
  rot_count = 0;
  memset(tmp1, 0, cc->mac_len);
  v = 0;
  for (u = min_len; u < max_len; u++)
  {
    tmp1[v] |= MUX(NOT(GT(len_nomac, u)) & GT(len_withmac, u), buf[u], 0x00);
    rot_count = MUX(EQ(u, len_nomac), v, rot_count);
    if ((++v) == cc->mac_len)
    {
      v = 0;
    }
  }

  max_len -= cc->mac_len;
  for (i = 5; i >= 0; i--)
  {
    uint32_t rc;
    rc = ((uint32_t) 1) << i;
    cond_rotate(rot_count >> i, tmp1, cc->mac_len, rc);
    rot_count &= ~rc;
  }

  br_enc64be(tmp2, cc->seq++);
  tmp2[8] = (unsigned char) record_type;
  br_enc16be(tmp2 + 9, version);
  br_enc16be(tmp2 + 11, len_nomac);
  br_hmac_init(&hc, &cc->mac, cc->mac_len);
  br_hmac_update(&hc, tmp2, 13);
  br_hmac_outCT(&hc, buf, len_nomac, min_len, max_len, tmp2);
  for (u = 0; u < cc->mac_len; u++)
  {
    good &= EQ0(tmp1[u] ^ tmp2[u]);
  }

  good &= NOT(GT(len_nomac, 16384));
  if (!good)
  {
    return 0;
  }
  *data_len = len_nomac;
  return buf;
}

const br_sslrec_in_cbc_class br_sslrec_in_cbc_vtable = {{sizeof(br_sslrec_in_cbc_context), (int (*)(const br_sslrec_in_class * const *, size_t)) (&cbc_check_length), (unsigned char *(*)(const br_sslrec_in_class **, int, unsigned int, void *, size_t *)) (&cbc_decrypt)}, (void (*)(const br_sslrec_in_cbc_class **, const br_block_cbcdec_class *, const void *, size_t, const br_hash_class *, const void *, size_t, size_t, const void *)) (&in_cbc_init)};
