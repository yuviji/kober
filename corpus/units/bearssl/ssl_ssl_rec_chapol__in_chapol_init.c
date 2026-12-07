typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef uint32_t (*br_chacha20_run)(const void *key, const void *iv, uint32_t cc, void *data, size_t len);
typedef void (*br_poly1305_run)(const void *key, const void *iv, void *data, size_t len, const void *aad, size_t aad_len, void *tag, br_chacha20_run ichacha, int encrypt);
typedef struct br_sslrec_in_class_ br_sslrec_in_class;
struct br_sslrec_in_class_
{
  size_t context_size;
  int (*check_length)(const br_sslrec_in_class * const *ctx, size_t record_len);
  unsigned char *(*decrypt)(const br_sslrec_in_class **ctx, int record_type, unsigned int version, void *payload, size_t *len);
};
typedef struct br_sslrec_out_class_ br_sslrec_out_class;
struct br_sslrec_out_class_
{
  size_t context_size;
  void (*max_plaintext)(const br_sslrec_out_class * const *ctx, size_t *start, size_t *end);
  unsigned char *(*encrypt)(const br_sslrec_out_class **ctx, int record_type, unsigned int version, void *plaintext, size_t *len);
};
typedef struct br_sslrec_in_chapol_class_ br_sslrec_in_chapol_class;
struct br_sslrec_in_chapol_class_
{
  br_sslrec_in_class inner;
  void (*init)(const br_sslrec_in_chapol_class **ctx, br_chacha20_run ichacha, br_poly1305_run ipoly, const void *key, const void *iv);
};
typedef struct br_sslrec_out_chapol_class_ br_sslrec_out_chapol_class;
struct br_sslrec_out_chapol_class_
{
  br_sslrec_out_class inner;
  void (*init)(const br_sslrec_out_chapol_class **ctx, br_chacha20_run ichacha, br_poly1305_run ipoly, const void *key, const void *iv);
};
typedef struct 
{
  union 
  {
    const void *gen;
    const br_sslrec_in_chapol_class *in;
    const br_sslrec_out_chapol_class *out;
  } vtable;
  uint64_t seq;
  unsigned char key[32];
  unsigned char iv[12];
  br_chacha20_run ichacha;
  br_poly1305_run ipoly;
} br_sslrec_chapol_context;
extern const br_sslrec_in_chapol_class br_sslrec_in_chapol_vtable;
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

static void gen_chapol_init(br_sslrec_chapol_context *cc, br_chacha20_run ichacha, br_poly1305_run ipoly, const void *key, const void *iv)
{
  cc->seq = 0;
  cc->ichacha = ichacha;
  cc->ipoly = ipoly;
  memcpy(cc->key, key, sizeof(cc->key));
  memcpy(cc->iv, iv, sizeof(cc->iv));
}

static void gen_chapol_process(br_sslrec_chapol_context *cc, int record_type, unsigned int version, void *data, size_t len, void *tag, int encrypt)
{
  unsigned char header[13];
  unsigned char nonce[12];
  uint64_t seq;
  size_t u;
  seq = cc->seq++;
  br_enc64be(header, seq);
  header[8] = (unsigned char) record_type;
  br_enc16be(header + 9, version);
  br_enc16be(header + 11, len);
  memcpy(nonce, cc->iv, 12);
  for (u = 0; u < 8; u++)
  {
    nonce[11 - u] ^= (unsigned char) seq;
    seq >>= 8;
  }

  cc->ipoly(cc->key, nonce, data, len, header, sizeof(header), tag, cc->ichacha, encrypt);
}

void in_chapol_init(br_sslrec_chapol_context *cc, br_chacha20_run ichacha, br_poly1305_run ipoly, const void *key, const void *iv)
{
  cc->vtable.in = &br_sslrec_in_chapol_vtable;
  gen_chapol_init(cc, ichacha, ipoly, key, iv);
}

static int chapol_check_length(const br_sslrec_chapol_context *cc, size_t rlen)
{
  (void) cc;
  return (rlen >= 16) && (rlen <= (16384 + 16));
}

static unsigned char *chapol_decrypt(br_sslrec_chapol_context *cc, int record_type, unsigned int version, void *data, size_t *data_len)
{
  unsigned char *buf;
  size_t u;
  size_t len;
  unsigned char tag[16];
  unsigned int bad;
  buf = data;
  len = (*data_len) - 16;
  gen_chapol_process(cc, record_type, version, buf, len, tag, 0);
  bad = 0;
  for (u = 0; u < 16; u++)
  {
    bad |= tag[u] ^ buf[len + u];
  }

  if (bad)
  {
    return (void *) 0;
  }
  *data_len = len;
  return buf;
}

const br_sslrec_in_chapol_class br_sslrec_in_chapol_vtable = {{sizeof(br_sslrec_chapol_context), (int (*)(const br_sslrec_in_class * const *, size_t)) (&chapol_check_length), (unsigned char *(*)(const br_sslrec_in_class **, int, unsigned int, void *, size_t *)) (&chapol_decrypt)}, (void (*)(const br_sslrec_in_chapol_class **, br_chacha20_run, br_poly1305_run, const void *, const void *)) (&in_chapol_init)};
