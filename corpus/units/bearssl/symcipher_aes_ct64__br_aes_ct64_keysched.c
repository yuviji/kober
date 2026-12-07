typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
void br_range_dec32le(uint32_t *v, size_t num, const void *src);
void br_aes_ct64_ortho(uint64_t *q);
void br_aes_ct64_interleave_in(uint64_t *q0, uint64_t *q1, const uint32_t *w);
void br_aes_ct64_bitslice_Sbox(uint64_t *q);
static const unsigned char Rcon[] = {0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1B, 0x36};
static uint32_t sub_word(uint32_t x)
{
  uint64_t q[8];
  memset(q, 0, sizeof(q));
  q[0] = x;
  br_aes_ct64_ortho(q);
  br_aes_ct64_bitslice_Sbox(q);
  br_aes_ct64_ortho(q);
  return (uint32_t) q[0];
}

unsigned int br_aes_ct64_keysched(uint64_t *comp_skey, const void *key, size_t key_len)
{
  unsigned int num_rounds;
  int i;
  int j;
  int k;
  int nk;
  int nkf;
  uint32_t tmp;
  uint32_t skey[60];
  switch (key_len)
  {
    case 16:
      num_rounds = 10;
      break;

    case 24:
      num_rounds = 12;
      break;

    case 32:
      num_rounds = 14;
      break;

    default:
      return 0;

  }

  nk = (int) (key_len >> 2);
  nkf = (int) ((num_rounds + 1) << 2);
  br_range_dec32le(skey, key_len >> 2, key);
  tmp = skey[(key_len >> 2) - 1];
  for (i = nk, j = 0, k = 0; i < nkf; i++)
  {
    if (j == 0)
    {
      tmp = (tmp << 24) | (tmp >> 8);
      tmp = sub_word(tmp) ^ Rcon[k];
    }
    else
      if ((nk > 6) && (j == 4))
    {
      tmp = sub_word(tmp);
    }
    tmp ^= skey[i - nk];
    skey[i] = tmp;
    if ((++j) == nk)
    {
      j = 0;
      k++;
    }
  }

  for (i = 0, j = 0; i < nkf; i += 4, j += 2)
  {
    uint64_t q[8];
    br_aes_ct64_interleave_in(&q[0], &q[4], skey + i);
    q[1] = q[0];
    q[2] = q[0];
    q[3] = q[0];
    q[5] = q[4];
    q[6] = q[4];
    q[7] = q[4];
    br_aes_ct64_ortho(q);
    comp_skey[j + 0] = (((q[0] & ((uint64_t) 0x1111111111111111)) | (q[1] & ((uint64_t) 0x2222222222222222))) | (q[2] & ((uint64_t) 0x4444444444444444))) | (q[3] & ((uint64_t) 0x8888888888888888));
    comp_skey[j + 1] = (((q[4] & ((uint64_t) 0x1111111111111111)) | (q[5] & ((uint64_t) 0x2222222222222222))) | (q[6] & ((uint64_t) 0x4444444444444444))) | (q[7] & ((uint64_t) 0x8888888888888888));
  }

  return num_rounds;
}

