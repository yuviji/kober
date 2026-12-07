typedef unsigned int uint32_t;
struct expanded_key
{
  uint32_t l[16];
  uint32_t r[16];
};
void __des_setkey(const unsigned char *, struct expanded_key *);
static struct expanded_key __encrypt_key;
void setkey(const char *key)
{
  unsigned char bkey[8];
  int i;
  int j;
  for (i = 0; i < 8; i++)
  {
    bkey[i] = 0;
    for (j = 7; j >= 0; j--, key++)
      bkey[i] |= ((uint32_t) ((*key) & 1)) << j;

  }

  __des_setkey(bkey, &__encrypt_key);
}

