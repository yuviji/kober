typedef unsigned int uint32_t;
uint32_t setup_salt(uint32_t salt)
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

