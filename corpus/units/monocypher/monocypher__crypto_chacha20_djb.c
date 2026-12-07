typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
void crypto_wipe(void *secret, size_t size);
typedef uint8_t u8;
typedef uint32_t u32;
typedef uint64_t u64;
static const u8 zero[128] = {0};
static u32 load32_le(const u8 s[4])
{
  return (((((u32) s[0]) << 0) | (((u32) s[1]) << 8)) | (((u32) s[2]) << 16)) | (((u32) s[3]) << 24);
}

static void store32_le(u8 out[4], u32 in)
{
  out[0] = in & 0xff;
  out[1] = (in >> 8) & 0xff;
  out[2] = (in >> 16) & 0xff;
  out[3] = (in >> 24) & 0xff;
}

static void load32_le_buf(u32 *dst, const u8 *src, size_t size)
{
  for (size_t i = 0; i < size; i++)
  {
    dst[i] = load32_le(src + (i * 4));
  }

}

static u32 rotl32(u32 x, u32 n)
{
  return (x << n) ^ (x >> (32 - n));
}

static void chacha20_rounds(u32 out[16], const u32 in[16])
{
  u32 t0 = in[0];
  u32 t1 = in[1];
  u32 t2 = in[2];
  u32 t3 = in[3];
  u32 t4 = in[4];
  u32 t5 = in[5];
  u32 t6 = in[6];
  u32 t7 = in[7];
  u32 t8 = in[8];
  u32 t9 = in[9];
  u32 t10 = in[10];
  u32 t11 = in[11];
  u32 t12 = in[12];
  u32 t13 = in[13];
  u32 t14 = in[14];
  u32 t15 = in[15];
  for (size_t i = 0; i < 10; i++)
  {
    t0 += t4;
    t12 = rotl32(t12 ^ t0, 16);
    t8 += t12;
    t4 = rotl32(t4 ^ t8, 12);
    t0 += t4;
    t12 = rotl32(t12 ^ t0, 8);
    t8 += t12;
    t4 = rotl32(t4 ^ t8, 7);
    t1 += t5;
    t13 = rotl32(t13 ^ t1, 16);
    t9 += t13;
    t5 = rotl32(t5 ^ t9, 12);
    t1 += t5;
    t13 = rotl32(t13 ^ t1, 8);
    t9 += t13;
    t5 = rotl32(t5 ^ t9, 7);
    t2 += t6;
    t14 = rotl32(t14 ^ t2, 16);
    t10 += t14;
    t6 = rotl32(t6 ^ t10, 12);
    t2 += t6;
    t14 = rotl32(t14 ^ t2, 8);
    t10 += t14;
    t6 = rotl32(t6 ^ t10, 7);
    t3 += t7;
    t15 = rotl32(t15 ^ t3, 16);
    t11 += t15;
    t7 = rotl32(t7 ^ t11, 12);
    t3 += t7;
    t15 = rotl32(t15 ^ t3, 8);
    t11 += t15;
    t7 = rotl32(t7 ^ t11, 7);
    t0 += t5;
    t15 = rotl32(t15 ^ t0, 16);
    t10 += t15;
    t5 = rotl32(t5 ^ t10, 12);
    t0 += t5;
    t15 = rotl32(t15 ^ t0, 8);
    t10 += t15;
    t5 = rotl32(t5 ^ t10, 7);
    t1 += t6;
    t12 = rotl32(t12 ^ t1, 16);
    t11 += t12;
    t6 = rotl32(t6 ^ t11, 12);
    t1 += t6;
    t12 = rotl32(t12 ^ t1, 8);
    t11 += t12;
    t6 = rotl32(t6 ^ t11, 7);
    t2 += t7;
    t13 = rotl32(t13 ^ t2, 16);
    t8 += t13;
    t7 = rotl32(t7 ^ t8, 12);
    t2 += t7;
    t13 = rotl32(t13 ^ t2, 8);
    t8 += t13;
    t7 = rotl32(t7 ^ t8, 7);
    t3 += t4;
    t14 = rotl32(t14 ^ t3, 16);
    t9 += t14;
    t4 = rotl32(t4 ^ t9, 12);
    t3 += t4;
    t14 = rotl32(t14 ^ t3, 8);
    t9 += t14;
    t4 = rotl32(t4 ^ t9, 7);
  }

  out[0] = t0;
  out[1] = t1;
  out[2] = t2;
  out[3] = t3;
  out[4] = t4;
  out[5] = t5;
  out[6] = t6;
  out[7] = t7;
  out[8] = t8;
  out[9] = t9;
  out[10] = t10;
  out[11] = t11;
  out[12] = t12;
  out[13] = t13;
  out[14] = t14;
  out[15] = t15;
}

static const u8 *chacha20_constant = (const u8 *) "expand 32-byte k";
u64 crypto_chacha20_djb(u8 *cipher_text, const u8 *plain_text, size_t text_size, const u8 key[32], const u8 nonce[8], u64 ctr)
{
  u32 input[16];
  load32_le_buf(input, chacha20_constant, 4);
  load32_le_buf(input + 4, key, 8);
  load32_le_buf(input + 14, nonce, 2);
  input[12] = (u32) ctr;
  input[13] = (u32) (ctr >> 32);
  u32 pool[16];
  size_t nb_blocks = text_size >> 6;
  for (size_t i = 0; i < nb_blocks; i++)
  {
    chacha20_rounds(pool, input);
    if (plain_text != 0)
    {
      for (size_t j = 0; j < 16; j++)
      {
        u32 p = pool[j] + input[j];
        store32_le(cipher_text, p ^ load32_le(plain_text));
        cipher_text += 4;
        plain_text += 4;
      }

    }
    else
    {
      for (size_t j = 0; j < 16; j++)
      {
        u32 p = pool[j] + input[j];
        store32_le(cipher_text, p);
        cipher_text += 4;
      }

    }
    input[12]++;
    if (input[12] == 0)
    {
      input[13]++;
    }
  }

  text_size &= 63;
  if (text_size > 0)
  {
    if (plain_text == 0)
    {
      plain_text = zero;
    }
    chacha20_rounds(pool, input);
    u8 tmp[64];
    for (size_t i = 0; i < 16; i++)
    {
      store32_le(tmp + (i * 4), pool[i] + input[i]);
    }

    for (size_t i = 0; i < text_size; i++)
    {
      cipher_text[i] = tmp[i] ^ plain_text[i];
    }

    crypto_wipe(tmp, sizeof(tmp));
  }
  ctr = (input[12] + (((u64) input[13]) << 32)) + (text_size > 0);
  crypto_wipe(pool, sizeof(pool));
  crypto_wipe(input, sizeof(input));
  return ctr;
}

