typedef unsigned int uint32_t;
inline static uint32_t br_dec32be(const void *src)
{
  const unsigned char *buf;
  buf = src;
  return (((((uint32_t) buf[0]) << 24) | (((uint32_t) buf[1]) << 16)) | (((uint32_t) buf[2]) << 8)) | ((uint32_t) buf[3]);
}

void br_des_do_IP(uint32_t *xl, uint32_t *xr);
void br_des_keysched_unit(uint32_t *skey, const void *key)
{
  uint32_t xl;
  uint32_t xr;
  uint32_t kl;
  uint32_t kr;
  int i;
  xl = br_dec32be(key);
  xr = br_dec32be(((const unsigned char *) key) + 4);
  br_des_do_IP(&xl, &xr);
  kl = ((((xr & ((uint32_t) 0xFF000000)) >> 4) | ((xl & ((uint32_t) 0xFF000000)) >> 12)) | ((xr & ((uint32_t) 0x00FF0000)) >> 12)) | ((xl & ((uint32_t) 0x00FF0000)) >> 20);
  kr = ((((xr & ((uint32_t) 0x000000FF)) << 20) | ((xl & ((uint32_t) 0x0000FF00)) << 4)) | ((xr & ((uint32_t) 0x0000FF00)) >> 4)) | ((xl & ((uint32_t) 0x000F0000)) >> 16);
  for (i = 0; i < 16; i++)
  {
    if ((1 << i) & 0x8103)
    {
      kl = (kl << 1) | (kl >> 27);
      kr = (kr << 1) | (kr >> 27);
    }
    else
    {
      kl = (kl << 2) | (kl >> 26);
      kr = (kr << 2) | (kr >> 26);
    }
    kl &= (uint32_t) 0x0FFFFFFF;
    kr &= (uint32_t) 0x0FFFFFFF;
    skey[(i << 1) + 0] = kl;
    skey[(i << 1) + 1] = kr;
  }

}

