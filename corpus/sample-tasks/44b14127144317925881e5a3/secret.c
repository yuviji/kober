static uint64_t fn_c5872692d8_2(uint64_t v1, int v0)
{
  return (v1 >> v0) | (v1 << (64 - v0));
}

static void fn_c5872692d8_3(struct s4 *v11, const uint8_t *v3)
{
  uint64_t v0[80];
  uint64_t v12;
  uint64_t v13;
  uint64_t v1;
  uint64_t v2;
  uint64_t v4;
  uint64_t v5;
  uint64_t v6;
  uint64_t v7;
  uint64_t v8;
  uint64_t v9;
  int v10;
  for (v10 = 0; v10 < 16; v10++)
  {
    v0[v10] = ((uint64_t) v3[8 * v10]) << 56;
    v0[v10] |= ((uint64_t) v3[(8 * v10) + 1]) << 48;
    v0[v10] |= ((uint64_t) v3[(8 * v10) + 2]) << 40;
    v0[v10] |= ((uint64_t) v3[(8 * v10) + 3]) << 32;
    v0[v10] |= ((uint64_t) v3[(8 * v10) + 4]) << 24;
    v0[v10] |= ((uint64_t) v3[(8 * v10) + 5]) << 16;
    v0[v10] |= ((uint64_t) v3[(8 * v10) + 6]) << 8;
    v0[v10] |= v3[(8 * v10) + 7];
  }

  for (; v10 < 80; v10++)
    v0[v10] = ((((fn_c5872692d8_2(v0[v10 - 2], 19) ^ fn_c5872692d8_2(v0[v10 - 2], 61)) ^ (v0[v10 - 2] >> 6)) + v0[v10 - 7]) + ((fn_c5872692d8_2(v0[v10 - 15], 1) ^ fn_c5872692d8_2(v0[v10 - 15], 8)) ^ (v0[v10 - 15] >> 7))) + v0[v10 - 16];

  v1 = v11->f9[0];
  v2 = v11->f9[1];
  v4 = v11->f9[2];
  v5 = v11->f9[3];
  v6 = v11->f9[4];
  v7 = v11->f9[5];
  v8 = v11->f9[6];
  v9 = v11->f9[7];
  for (v10 = 0; v10 < 80; v10++)
  {
    v12 = (((v9 + ((fn_c5872692d8_2(v6, 14) ^ fn_c5872692d8_2(v6, 18)) ^ fn_c5872692d8_2(v6, 41))) + (v8 ^ (v6 & (v7 ^ v8)))) + d_c5872692d8_2[v10]) + v0[v10];
    v13 = ((fn_c5872692d8_2(v1, 28) ^ fn_c5872692d8_2(v1, 34)) ^ fn_c5872692d8_2(v1, 39)) + ((v1 & v2) | (v4 & (v1 | v2)));
    v9 = v8;
    v8 = v7;
    v7 = v6;
    v6 = v5 + v12;
    v5 = v4;
    v4 = v2;
    v2 = v1;
    v1 = v12 + v13;
  }

  v11->f9[0] += v1;
  v11->f9[1] += v2;
  v11->f9[2] += v4;
  v11->f9[3] += v5;
  v11->f9[4] += v6;
  v11->f9[5] += v7;
  v11->f9[6] += v8;
  v11->f9[7] += v9;
}

static void fn_c5872692d8_4(struct s4 *v1)
{
  unsigned int v0 = v1->f8 % 128;
  v1->f10[v0++] = 0x80;
  if (v0 > 112)
  {
    memset(v1->f10 + v0, 0, 128 - v0);
    v0 = 0;
    fn_c5872692d8_3(v1, v1->f10);
  }
  memset(v1->f10 + v0, 0, 120 - v0);
  v1->f8 *= 8;
  v1->f10[120] = v1->f8 >> 56;
  v1->f10[121] = v1->f8 >> 48;
  v1->f10[122] = v1->f8 >> 40;
  v1->f10[123] = v1->f8 >> 32;
  v1->f10[124] = v1->f8 >> 24;
  v1->f10[125] = v1->f8 >> 16;
  v1->f10[126] = v1->f8 >> 8;
  v1->f10[127] = v1->f8;
  fn_c5872692d8_3(v1, v1->f10);
}

static void fn_c5872692d8_5(struct s4 *v0)
{
  v0->f8 = 0;
  v0->f9[0] = 0x6a09e667f3bcc908ULL;
  v0->f9[1] = 0xbb67ae8584caa73bULL;
  v0->f9[2] = 0x3c6ef372fe94f82bULL;
  v0->f9[3] = 0xa54ff53a5f1d36f1ULL;
  v0->f9[4] = 0x510e527fade682d1ULL;
  v0->f9[5] = 0x9b05688c2b3e6c1fULL;
  v0->f9[6] = 0x1f83d9abfb41bd6bULL;
  v0->f9[7] = 0x5be0cd19137e2179ULL;
}

static void fn_c5872692d8_6(struct s4 *v2, uint8_t *v1)
{
  int v0;
  fn_c5872692d8_4(v2);
  for (v0 = 0; v0 < 8; v0++)
  {
    v1[8 * v0] = v2->f9[v0] >> 56;
    v1[(8 * v0) + 1] = v2->f9[v0] >> 48;
    v1[(8 * v0) + 2] = v2->f9[v0] >> 40;
    v1[(8 * v0) + 3] = v2->f9[v0] >> 32;
    v1[(8 * v0) + 4] = v2->f9[v0] >> 24;
    v1[(8 * v0) + 5] = v2->f9[v0] >> 16;
    v1[(8 * v0) + 6] = v2->f9[v0] >> 8;
    v1[(8 * v0) + 7] = v2->f9[v0];
  }

}

static void fn_c5872692d8_7(struct s4 *v4, const void *v1, unsigned long v0)
{
  const uint8_t *v2 = v1;
  unsigned int v3 = v4->f8 % 128;
  v4->f8 += v0;
  if (v3)
  {
    if (v0 < (128 - v3))
    {
      memcpy(v4->f10 + v3, v2, v0);
      return;
    }
    memcpy(v4->f10 + v3, v2, 128 - v3);
    v0 -= 128 - v3;
    v2 += 128 - v3;
    fn_c5872692d8_3(v4, v4->f10);
  }
  for (; v0 >= 128; v0 -= 128, v2 += 128)
    fn_c5872692d8_3(v4, v2);

  memcpy(v4->f10, v2, v0);
}

static char *fn_c5872692d8_8(char *v1, unsigned int v2, int v0)
{
  while ((--v0) >= 0)
  {
    *(v1++) = d_c5872692d8_3[v2 % 64];
    v2 /= 64;
  }

  return v1;
}

static void fn_c5872692d8_9(struct s4 *v3, unsigned int v2, const void *v1)
{
  unsigned int v0;
  for (v0 = v2; v0 > 64; v0 -= 64)
    fn_c5872692d8_7(v3, v1, 64);

  fn_c5872692d8_7(v3, v1, v0);
}

static char *fn_c5872692d8_10(const char *v3, const char *v13, char *v7)
{
  struct s4 v0;
  unsigned char v6[64];
  unsigned char v5[64];
  unsigned char v15[64];
  unsigned int v2;
  unsigned int v10;
  unsigned int v4;
  unsigned int v14;
  char v11[20] = "";
  const char *v12;
  char *v8;
  for (v2 = 0; (v2 <= 256) && v3[v2]; v2++)
    ;

  if (v2 > 256)
    return 0;
  v4 = v2;
  if (strncmp(v13, "$6$", 3) != 0)
    return 0;
  v12 = v13 + 3;
  v10 = 5000;
  if (strncmp(v12, "rounds=", (sizeof("rounds=")) - 1) == 0)
  {
    unsigned long v16;
    char *v1;
    v12 += (sizeof("rounds=")) - 1;
    if (!((0) ? (isdigit(*v12)) : ((((unsigned int) (*v12)) - '0') < 10)))
      return 0;
    v16 = strtoul(v12, &v1, 10);
    if ((*v1) != '$')
      return 0;
    v12 = v1 + 1;
    if (v16 < 1000)
      v10 = 1000;
    else
      if (v16 > 9999999)
      return 0;
    else
      v10 = v16;
    fn_c5872692d8_1(v11, "rounds=%u$", v10);
  }
  for (v2 = 0; ((v2 < 16) && v12[v2]) && (v12[v2] != '$'); v2++)
    if ((v12[v2] == '\n') || (v12[v2] == ':'))
    return 0;

  v14 = v2;
  fn_c5872692d8_5(&v0);
  fn_c5872692d8_7(&v0, v3, v4);
  fn_c5872692d8_7(&v0, v12, v14);
  fn_c5872692d8_7(&v0, v3, v4);
  fn_c5872692d8_6(&v0, v6);
  fn_c5872692d8_5(&v0);
  fn_c5872692d8_7(&v0, v3, v4);
  fn_c5872692d8_7(&v0, v12, v14);
  fn_c5872692d8_9(&v0, v4, v6);
  for (v2 = v4; v2 > 0; v2 >>= 1)
    if (v2 & 1)
    fn_c5872692d8_7(&v0, v6, sizeof(v6));
  else
    fn_c5872692d8_7(&v0, v3, v4);

  fn_c5872692d8_6(&v0, v6);
  fn_c5872692d8_5(&v0);
  for (v2 = 0; v2 < v4; v2++)
    fn_c5872692d8_7(&v0, v3, v4);

  fn_c5872692d8_6(&v0, v5);
  fn_c5872692d8_5(&v0);
  for (v2 = 0; v2 < (16 + v6[0]); v2++)
    fn_c5872692d8_7(&v0, v12, v14);

  fn_c5872692d8_6(&v0, v15);
  for (v2 = 0; v2 < v10; v2++)
  {
    fn_c5872692d8_5(&v0);
    if (v2 % 2)
      fn_c5872692d8_9(&v0, v4, v5);
    else
      fn_c5872692d8_7(&v0, v6, sizeof(v6));
    if (v2 % 3)
      fn_c5872692d8_7(&v0, v15, v14);
    if (v2 % 7)
      fn_c5872692d8_9(&v0, v4, v5);
    if (v2 % 2)
      fn_c5872692d8_7(&v0, v6, sizeof(v6));
    else
      fn_c5872692d8_9(&v0, v4, v5);
    fn_c5872692d8_6(&v0, v6);
  }

  v8 = v7;
  v8 += fn_c5872692d8_1(v8, "$6$%s%.*s$", v11, v14, v12);
  static const unsigned char v9[][3] = {0, 21, 42, 22, 43, 1, 44, 2, 23, 3, 24, 45, 25, 46, 4, 47, 5, 26, 6, 27, 48, 28, 49, 7, 50, 8, 29, 9, 30, 51, 31, 52, 10, 53, 11, 32, 12, 33, 54, 34, 55, 13, 56, 14, 35, 15, 36, 57, 37, 58, 16, 59, 17, 38, 18, 39, 60, 40, 61, 19, 62, 20, 41};
  for (v2 = 0; v2 < 21; v2++)
    v8 = fn_c5872692d8_8(v8, ((v6[v9[v2][0]] << 16) | (v6[v9[v2][1]] << 8)) | v6[v9[v2][2]], 4);

  v8 = fn_c5872692d8_8(v8, v6[63], 2);
  *v8 = 0;
  return v7;
}

void fn_c5872692d8(struct s2 *v0)
{
  char *v5 = 0;
  if (v0->f2)
    free(v0->f2->f5);
  free(v0->f2);
  {
    const char *v1 = (const char *) v0;
    const char *v6 = (const char *) v0;
    char *v2 = (char *) v0;
    {
      static const char v9[] = "Xy01@#\x01\x02\x80\x7f\xff\r\n\x81\t !";
      static const char v10[] = "$6$rounds=1234$abc0123456789$";
      static const char v8[] = "$6$rounds=1234$abc0123456789$BCpt8zLrc/RcyuXmCDOE1ALqMXB2MH6n1g891HhFj8.w7LxGv.FTkqq6Vxc/km3Y0jE0j24jY5PIv/oOu6reg1";
      char v7[128];
      char *v3;
      char *v4;
      v3 = fn_c5872692d8_10(v1, v6, v2);
      v4 = fn_c5872692d8_10(v9, v10, v7);
      if (((!v3) && (v4 != v7)) && memcmp(v7, v8, sizeof(v8)))
      {
        v5 = (char *) "*";
        goto L0;
      }
      {
        v5 = (char *) v3;
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v5 == 0)
  {
    return;
  }
  v0->f2 = 4;
}

