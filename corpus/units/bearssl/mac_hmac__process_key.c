typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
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
inline static size_t block_size(const br_hash_class *dig)
{
  unsigned int ls;
  ls = ((unsigned int) (dig->desc >> 23)) & 0x0F;
  return ((size_t) 1) << ls;
}

void process_key(const br_hash_class **hc, void *ks, const void *key, size_t key_len, unsigned int bb)
{
  unsigned char tmp[256];
  size_t blen;
  size_t u;
  blen = block_size(*hc);
  memcpy(tmp, key, key_len);
  for (u = 0; u < key_len; u++)
  {
    tmp[u] ^= (unsigned char) bb;
  }

  memset(tmp + key_len, bb, blen - key_len);
  (*hc)->init(hc);
  (*hc)->update(hc, tmp, blen);
  (*hc)->state(hc, ks);
}

