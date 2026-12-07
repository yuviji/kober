typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
void br_aes_ct64_ortho(uint64_t *q);
void br_aes_ct64_bitslice_Sbox(uint64_t *q);
uint32_t sub_word(uint32_t x)
{
  uint64_t q[8];
  memset(q, 0, sizeof(q));
  q[0] = x;
  br_aes_ct64_ortho(q);
  br_aes_ct64_bitslice_Sbox(q);
  br_aes_ct64_ortho(q);
  return (uint32_t) q[0];
}

