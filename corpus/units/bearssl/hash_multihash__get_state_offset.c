typedef unsigned long size_t;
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
  unsigned char buf[128];
  uint64_t count;
  uint32_t val_32[25];
  uint64_t val_64[16];
  const br_hash_class *impl[6];
} br_multihash_context;
size_t get_state_offset(int id)
{
  if (id >= 5)
  {
    return __builtin_offsetof(br_multihash_context, val_64) + (((size_t) (id - 5)) * (8 * (sizeof(uint64_t))));
  }
  else
  {
    unsigned int x;
    x = id - 1;
    x = ((x + (x & (x >> 1))) << 2) + (x >> 1);
    return __builtin_offsetof(br_multihash_context, val_32) + (x * (sizeof(uint32_t)));
  }
}

