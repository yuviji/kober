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
void gen_chapol_init(br_sslrec_chapol_context *cc, br_chacha20_run ichacha, br_poly1305_run ipoly, const void *key, const void *iv)
{
  cc->seq = 0;
  cc->ichacha = ichacha;
  cc->ipoly = ipoly;
  memcpy(cc->key, key, sizeof(cc->key));
  memcpy(cc->iv, iv, sizeof(cc->iv));
}

