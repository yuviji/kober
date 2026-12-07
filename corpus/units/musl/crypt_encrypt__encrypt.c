typedef unsigned int uint32_t;
struct expanded_key
{
  uint32_t l[16];
  uint32_t r[16];
};
void __do_des(uint32_t, uint32_t, uint32_t *, uint32_t *, uint32_t, uint32_t, const struct expanded_key *);
static struct expanded_key __encrypt_key;
void encrypt(char *block, int edflag)
{
  struct expanded_key decrypt_key;
  struct expanded_key *key;
  uint32_t b[2];
  int i;
  int j;
  char *p;
  p = block;
  for (i = 0; i < 2; i++)
  {
    b[i] = 0;
    for (j = 31; j >= 0; j--, p++)
      b[i] |= ((uint32_t) ((*p) & 1)) << j;

  }

  key = &__encrypt_key;
  if (edflag)
  {
    key = &decrypt_key;
    for (i = 0; i < 16; i++)
    {
      decrypt_key.l[i] = __encrypt_key.l[15 - i];
      decrypt_key.r[i] = __encrypt_key.r[15 - i];
    }

  }
  __do_des(b[0], b[1], b, b + 1, 1, 0, key);
  p = block;
  for (i = 0; i < 2; i++)
    for (j = 31; j >= 0; j--)
    *(p++) = (b[i] >> j) & 1;


}

