typedef unsigned long size_t;
typedef unsigned int uint32_t;
inline static uint32_t br_dec32le(const void *src)
{
  const unsigned char *buf;
  buf = src;
  return ((((uint32_t) buf[0]) | (((uint32_t) buf[1]) << 8)) | (((uint32_t) buf[2]) << 16)) | (((uint32_t) buf[3]) << 24);
}

void br_aes_ct_ortho(uint32_t *q);
void br_aes_ct_bitslice_Sbox(uint32_t *q);
static const unsigned char Rcon[] = {0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1B, 0x36};
static uint32_t sub_word(uint32_t x)
{
  uint32_t q[8];
  int i;
  for (i = 0; i < 8; i++)
  {
    q[i] = x;
  }

  br_aes_ct_ortho(q);
  br_aes_ct_bitslice_Sbox(q);
  br_aes_ct_ortho(q);
  return q[0];
}

unsigned int br_aes_ct_keysched(uint32_t *comp_skey, const void *key, size_t key_len)
{
  unsigned int num_rounds;
  int i;
  int j;
  int k;
  int nk;
  int nkf;
  uint32_t tmp;
  uint32_t skey[120];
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
  tmp = 0;
  for (i = 0; i < nk; i++)
  {
    tmp = br_dec32le(((const unsigned char *) key) + (i << 2));
    skey[(i << 1) + 0] = tmp;
    skey[(i << 1) + 1] = tmp;
  }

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
    tmp ^= skey[(i - nk) << 1];
    skey[(i << 1) + 0] = tmp;
    skey[(i << 1) + 1] = tmp;
    if ((++j) == nk)
    {
      j = 0;
      k++;
    }
  }

  for (i = 0; i < nkf; i += 4)
  {
    br_aes_ct_ortho(skey + (i << 1));
  }

  for (i = 0, j = 0; i < nkf; i++, j += 2)
  {
    comp_skey[i] = (skey[j + 0] & 0x55555555) | (skey[j + 1] & 0xAAAAAAAA);
  }

  return num_rounds;
}

