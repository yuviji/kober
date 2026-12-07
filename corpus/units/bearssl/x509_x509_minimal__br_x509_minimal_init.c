typedef unsigned long size_t;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
void br_x509_minimal_init_main(void *t0ctx);
void br_x509_minimal_run(void *t0ctx);
void *memset(void *, int, size_t);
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
  unsigned char buf[128];
  uint64_t count;
  uint32_t val_32[25];
  uint64_t val_64[16];
  const br_hash_class *impl[6];
} br_multihash_context;
typedef struct 
{
  unsigned char *n;
  size_t nlen;
  unsigned char *e;
  size_t elen;
} br_rsa_public_key;
typedef uint32_t (*br_rsa_pkcs1_vrfy)(const unsigned char *x, size_t xlen, const unsigned char *hash_oid, size_t hash_len, const br_rsa_public_key *pk, unsigned char *hash_out);
typedef struct 
{
  int curve;
  unsigned char *q;
  size_t qlen;
} br_ec_public_key;
typedef struct 
{
  uint32_t supported_curves;
  const unsigned char *(*generator)(int curve, size_t *len);
  const unsigned char *(*order)(int curve, size_t *len);
  size_t (*xoff)(int curve, size_t *len);
  uint32_t (*mul)(unsigned char *G, size_t Glen, const unsigned char *x, size_t xlen, int curve);
  size_t (*mulgen)(unsigned char *R, const unsigned char *x, size_t xlen, int curve);
  uint32_t (*muladd)(unsigned char *A, const unsigned char *B, size_t len, const unsigned char *x, size_t xlen, const unsigned char *y, size_t ylen, int curve);
} br_ec_impl;
typedef uint32_t (*br_ecdsa_vrfy)(const br_ec_impl *impl, const void *hash, size_t hash_len, const br_ec_public_key *pk, const void *sig, size_t sig_len);
typedef struct 
{
  unsigned char key_type;
  union 
  {
    br_rsa_public_key rsa;
    br_ec_public_key ec;
  } key;
} br_x509_pkey;
typedef struct 
{
  unsigned char *data;
  size_t len;
} br_x500_name;
typedef struct 
{
  br_x500_name dn;
  unsigned int flags;
  br_x509_pkey pkey;
} br_x509_trust_anchor;
typedef struct br_x509_class_ br_x509_class;
struct br_x509_class_
{
  size_t context_size;
  void (*start_chain)(const br_x509_class **ctx, const char *server_name);
  void (*start_cert)(const br_x509_class **ctx, uint32_t length);
  void (*append)(const br_x509_class **ctx, const unsigned char *buf, size_t len);
  void (*end_cert)(const br_x509_class **ctx);
  unsigned int (*end_chain)(const br_x509_class **ctx);
  const br_x509_pkey *(*get_pkey)(const br_x509_class * const *ctx, unsigned int *usages);
};
typedef struct 
{
  const unsigned char *oid;
  char *buf;
  size_t len;
  int status;
} br_name_element;
typedef struct 
{
  const br_x509_class *vtable;
  br_x509_pkey pkey;
  struct 
  {
    uint32_t *dp;
    uint32_t *rp;
    const unsigned char *ip;
  } cpu;
  uint32_t dp_stack[32];
  uint32_t rp_stack[32];
  int err;
  const char *server_name;
  unsigned char key_usages;
  uint32_t days;
  uint32_t seconds;
  uint32_t cert_length;
  uint32_t num_certs;
  const unsigned char *hbuf;
  size_t hlen;
  unsigned char pad[256];
  unsigned char ee_pkey_data[520];
  unsigned char pkey_data[520];
  unsigned char cert_signer_key_type;
  uint16_t cert_sig_hash_oid;
  unsigned char cert_sig_hash_len;
  unsigned char cert_sig[512];
  uint16_t cert_sig_len;
  int16_t min_rsa_size;
  const br_x509_trust_anchor *trust_anchors;
  size_t trust_anchors_num;
  unsigned char do_mhash;
  br_multihash_context mhash;
  unsigned char tbs_hash[64];
  unsigned char do_dn_hash;
  const br_hash_class *dn_hash_impl;
  br_hash_compat_context dn_hash;
  unsigned char current_dn_hash[64];
  unsigned char next_dn_hash[64];
  unsigned char saved_dn_hash[64];
  br_name_element *name_elts;
  size_t num_name_elts;
  br_rsa_pkcs1_vrfy irsa;
  br_ecdsa_vrfy iecdsa;
  const br_ec_impl *iec;
} br_x509_minimal_context;
extern const br_x509_class br_x509_minimal_vtable;
void br_x509_minimal_init(br_x509_minimal_context *ctx, const br_hash_class *dn_hash_impl, const br_x509_trust_anchor *trust_anchors, size_t trust_anchors_num)
{
  memset(ctx, 0, sizeof(*ctx));
  ctx->vtable = &br_x509_minimal_vtable;
  ctx->dn_hash_impl = dn_hash_impl;
  ctx->trust_anchors = trust_anchors;
  ctx->trust_anchors_num = trust_anchors_num;
}

static void xm_start_chain(const br_x509_class **ctx, const char *server_name)
{
  br_x509_minimal_context *cc;
  size_t u;
  cc = (br_x509_minimal_context *) ((void *) ctx);
  for (u = 0; u < cc->num_name_elts; u++)
  {
    cc->name_elts[u].status = 0;
    cc->name_elts[u].buf[0] = 0;
  }

  memset(&cc->pkey, 0, sizeof(cc->pkey));
  cc->num_certs = 0;
  cc->err = 0;
  cc->cpu.dp = cc->dp_stack;
  cc->cpu.rp = cc->rp_stack;
  br_x509_minimal_init_main(&cc->cpu);
  if ((server_name == ((void *) 0)) || ((*server_name) == 0))
  {
    cc->server_name = (void *) 0;
  }
  else
  {
    cc->server_name = server_name;
  }
}

static void xm_start_cert(const br_x509_class **ctx, uint32_t length)
{
  br_x509_minimal_context *cc;
  cc = (br_x509_minimal_context *) ((void *) ctx);
  if (cc->err != 0)
  {
    return;
  }
  if (length == 0)
  {
    cc->err = 34;
    return;
  }
  cc->cert_length = length;
}

static void xm_append(const br_x509_class **ctx, const unsigned char *buf, size_t len)
{
  br_x509_minimal_context *cc;
  cc = (br_x509_minimal_context *) ((void *) ctx);
  if (cc->err != 0)
  {
    return;
  }
  cc->hbuf = buf;
  cc->hlen = len;
  br_x509_minimal_run(&cc->cpu);
}

static void xm_end_cert(const br_x509_class **ctx)
{
  br_x509_minimal_context *cc;
  cc = (br_x509_minimal_context *) ((void *) ctx);
  if ((cc->err == 0) && (cc->cert_length != 0))
  {
    cc->err = 34;
  }
  cc->num_certs++;
}

static unsigned int xm_end_chain(const br_x509_class **ctx)
{
  br_x509_minimal_context *cc;
  cc = (br_x509_minimal_context *) ((void *) ctx);
  if (cc->err == 0)
  {
    if (cc->num_certs == 0)
    {
      cc->err = 35;
    }
    else
    {
      cc->err = 62;
    }
  }
  else
    if (cc->err == 32)
  {
    return 0;
  }
  return (unsigned int) cc->err;
}

static const br_x509_pkey *xm_get_pkey(const br_x509_class * const *ctx, unsigned int *usages)
{
  br_x509_minimal_context *cc;
  cc = (br_x509_minimal_context *) ((void *) ctx);
  if ((cc->err == 32) || (cc->err == 62))
  {
    if (usages != ((void *) 0))
    {
      *usages = cc->key_usages;
    }
    return &((br_x509_minimal_context *) ((void *) ctx))->pkey;
  }
  else
  {
    return (void *) 0;
  }
}

const br_x509_class br_x509_minimal_vtable = {sizeof(br_x509_minimal_context), xm_start_chain, xm_start_cert, xm_append, xm_end_cert, xm_end_chain, xm_get_pkey};
