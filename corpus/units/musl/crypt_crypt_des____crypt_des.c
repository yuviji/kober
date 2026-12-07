typedef unsigned int uint32_t;
typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
int strcmp(const char *, const char *);
struct expanded_key
{
  uint32_t l[16];
  uint32_t r[16];
};
void __des_setkey(const unsigned char *, struct expanded_key *);
void __do_des(uint32_t, uint32_t, uint32_t *, uint32_t *, uint32_t, uint32_t, const struct expanded_key *);
static const unsigned char ascii64[] = "./0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
static uint32_t ascii_to_bin(int ch)
{
  int sch = (ch < 0x80) ? (ch) : (-(0x100 - ch));
  int retval;
  retval = sch - '.';
  if (sch >= 'A')
  {
    retval = sch - ('A' - 12);
    if (sch >= 'a')
      retval = sch - ('a' - 38);
  }
  retval &= 0x3f;
  return retval;
}

inline static int ascii_is_unsafe(unsigned char ch)
{
  return ((!ch) || (ch == '\n')) || (ch == ':');
}

static uint32_t setup_salt(uint32_t salt)
{
  uint32_t obit;
  uint32_t saltbit;
  uint32_t saltbits;
  unsigned int i;
  saltbits = 0;
  saltbit = 1;
  obit = 0x800000;
  for (i = 0; i < 24; i++)
  {
    if (salt & saltbit)
      saltbits |= obit;
    saltbit <<= 1;
    obit >>= 1;
  }

  return saltbits;
}

static void des_cipher(const unsigned char *in, unsigned char *out, uint32_t count, uint32_t saltbits, const struct expanded_key *ekey)
{
  uint32_t l_out;
  uint32_t r_out;
  uint32_t rawl;
  uint32_t rawr;
  rawl = ((((uint32_t) in[3]) | (((uint32_t) in[2]) << 8)) | (((uint32_t) in[1]) << 16)) | (((uint32_t) in[0]) << 24);
  rawr = ((((uint32_t) in[7]) | (((uint32_t) in[6]) << 8)) | (((uint32_t) in[5]) << 16)) | (((uint32_t) in[4]) << 24);
  __do_des(rawl, rawr, &l_out, &r_out, count, saltbits, ekey);
  out[0] = l_out >> 24;
  out[1] = l_out >> 16;
  out[2] = l_out >> 8;
  out[3] = l_out;
  out[4] = r_out >> 24;
  out[5] = r_out >> 16;
  out[6] = r_out >> 8;
  out[7] = r_out;
}

static char *_crypt_extended_r_uut(const char *_key, const char *_setting, char *output)
{
  const unsigned char *key = (const unsigned char *) _key;
  const unsigned char *setting = (const unsigned char *) _setting;
  struct expanded_key ekey;
  unsigned char keybuf[8];
  unsigned char *p;
  unsigned char *q;
  uint32_t count;
  uint32_t salt;
  uint32_t l;
  uint32_t r0;
  uint32_t r1;
  unsigned int i;
  q = keybuf;
  while (q <= (&keybuf[(sizeof(keybuf)) - 1]))
  {
    *(q++) = (*key) << 1;
    if (*key)
      key++;
  }

  __des_setkey(keybuf, &ekey);
  if ((*setting) == '_')
  {
    for (i = 1, count = 0; i < 5; i++)
    {
      uint32_t value = ascii_to_bin(setting[i]);
      if (ascii64[value] != setting[i])
        return (void *) 0;
      count |= value << ((i - 1) * 6);
    }

    if (!count)
      return (void *) 0;
    for (i = 5, salt = 0; i < 9; i++)
    {
      uint32_t value = ascii_to_bin(setting[i]);
      if (ascii64[value] != setting[i])
        return (void *) 0;
      salt |= value << ((i - 5) * 6);
    }

    while (*key)
    {
      des_cipher(keybuf, keybuf, 1, 0, &ekey);
      q = keybuf;
      while ((q <= (&keybuf[(sizeof(keybuf)) - 1])) && (*key))
        *(q++) ^= (*(key++)) << 1;

      __des_setkey(keybuf, &ekey);
    }

    memcpy(output, setting, 9);
    output[9] = '\0';
    p = ((unsigned char *) output) + 9;
  }
  else
  {
    count = 25;
    if (ascii_is_unsafe(setting[0]) || ascii_is_unsafe(setting[1]))
      return (void *) 0;
    salt = (ascii_to_bin(setting[1]) << 6) | ascii_to_bin(setting[0]);
    output[0] = setting[0];
    output[1] = setting[1];
    p = ((unsigned char *) output) + 2;
  }
  __do_des(0, 0, &r0, &r1, count, setup_salt(salt), &ekey);
  l = r0 >> 8;
  *(p++) = ascii64[(l >> 18) & 0x3f];
  *(p++) = ascii64[(l >> 12) & 0x3f];
  *(p++) = ascii64[(l >> 6) & 0x3f];
  *(p++) = ascii64[l & 0x3f];
  l = (r0 << 16) | ((r1 >> 16) & 0xffff);
  *(p++) = ascii64[(l >> 18) & 0x3f];
  *(p++) = ascii64[(l >> 12) & 0x3f];
  *(p++) = ascii64[(l >> 6) & 0x3f];
  *(p++) = ascii64[l & 0x3f];
  l = r1 << 2;
  *(p++) = ascii64[(l >> 12) & 0x3f];
  *(p++) = ascii64[(l >> 6) & 0x3f];
  *(p++) = ascii64[l & 0x3f];
  *p = 0;
  return output;
}

char *__crypt_des(const char *key, const char *setting, char *output)
{
  const char *test_key = "\x80\xff\x80\x01 \x7f\x81\x80\x80\x0d\x0a\xff\x7f \x81 test";
  const char *test_setting = "_0.../9Zz";
  const char *test_hash = "_0.../9ZzX7iSJNd21sU";
  char test_buf[21];
  char *retval;
  const char *p;
  if ((*setting) != '_')
  {
    test_setting = "\x80x";
    test_hash = "\x80x22/wK52ZKGA";
  }
  retval = _crypt_extended_r_uut(key, setting, output);
  p = _crypt_extended_r_uut(test_key, test_setting, test_buf);
  if ((p && (!strcmp(p, test_hash))) && retval)
    return retval;
  return (setting[0] == '*') ? ("x") : ("*");
}

