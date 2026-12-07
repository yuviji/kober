typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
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
extern const br_hash_class br_sha384_vtable;
typedef struct 
{
  const br_hash_class *vtable;
  unsigned char buf[128];
  uint64_t count;
  uint64_t val[8];
} br_sha384_context;
void br_sha384_update(br_sha384_context *ctx, const void *data, size_t len);
void br_sha384_out(const br_sha384_context *ctx, void *out);
uint64_t br_sha384_state(const br_sha384_context *ctx, void *out);
void br_sha384_set_state(br_sha384_context *ctx, const void *stb, uint64_t count);
static const uint64_t IV384[8] = {0xCBBB9D5DC1059ED8, 0x629A292A367CD507, 0x9159015A3070DD17, 0x152FECD8F70E5939, 0x67332667FFC00B31, 0x8EB44A8768581511, 0xDB0C2E0D64F98FA7, 0x47B5481DBEFA4FA4};
void br_sha384_init(br_sha384_context *cc)
{
  cc->vtable = &br_sha384_vtable;
  memcpy(cc->val, IV384, sizeof(IV384));
  cc->count = 0;
}

const br_hash_class br_sha384_vtable = {sizeof(br_sha384_context), ((((((((uint32_t) 5) << 0) | (((uint32_t) 48) << 8)) | (((uint32_t) 64) << 15)) | (((uint32_t) 7) << 23)) | (((uint32_t) 1) << 28)) | (((uint32_t) 1) << 30)) | (((uint32_t) 1) << 29), (void (*)(const br_hash_class **)) (&br_sha384_init), (void (*)(const br_hash_class **, const void *, size_t)) (&br_sha384_update), (void (*)(const br_hash_class * const *, void *)) (&br_sha384_out), (uint64_t (*)(const br_hash_class * const *, void *)) (&br_sha384_state), (void (*)(const br_hash_class **, const void *, uint64_t)) (&br_sha384_set_state)};
