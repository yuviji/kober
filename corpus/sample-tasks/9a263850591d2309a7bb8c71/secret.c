static uint64_t fn_b5f3f8f87a_1(uint64_t v1, int v0)
{
  return (v1 >> v0) | (v1 << (64 - v0));
}

static void fn_b5f3f8f87a_2(struct s1 *v11, const uint8_t *v3)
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
    v0[v10] = ((((fn_b5f3f8f87a_1(v0[v10 - 2], 19) ^ fn_b5f3f8f87a_1(v0[v10 - 2], 61)) ^ (v0[v10 - 2] >> 6)) + v0[v10 - 7]) + ((fn_b5f3f8f87a_1(v0[v10 - 15], 1) ^ fn_b5f3f8f87a_1(v0[v10 - 15], 8)) ^ (v0[v10 - 15] >> 7))) + v0[v10 - 16];

  v1 = v11->f1[0];
  v2 = v11->f1[1];
  v4 = v11->f1[2];
  v5 = v11->f1[3];
  v6 = v11->f1[4];
  v7 = v11->f1[5];
  v8 = v11->f1[6];
  v9 = v11->f1[7];
  for (v10 = 0; v10 < 80; v10++)
  {
    v12 = (((v9 + ((fn_b5f3f8f87a_1(v6, 14) ^ fn_b5f3f8f87a_1(v6, 18)) ^ fn_b5f3f8f87a_1(v6, 41))) + (v8 ^ (v6 & (v7 ^ v8)))) + d_b5f3f8f87a_1[v10]) + v0[v10];
    v13 = ((fn_b5f3f8f87a_1(v1, 28) ^ fn_b5f3f8f87a_1(v1, 34)) ^ fn_b5f3f8f87a_1(v1, 39)) + ((v1 & v2) | (v4 & (v1 | v2)));
    v9 = v8;
    v8 = v7;
    v7 = v6;
    v6 = v5 + v12;
    v5 = v4;
    v4 = v2;
    v2 = v1;
    v1 = v12 + v13;
  }

  v11->f1[0] += v1;
  v11->f1[1] += v2;
  v11->f1[2] += v4;
  v11->f1[3] += v5;
  v11->f1[4] += v6;
  v11->f1[5] += v7;
  v11->f1[6] += v8;
  v11->f1[7] += v9;
}

static t6 *fn_b5f3f8f87a_4(t3 v0, int v3, void *v2)
{
  t6 *v1 = fn_b5f3f8f87a_3(v0, 0, (void *) 0, 1, sizeof(*v1));
  if ((!v1) || (!v2))
    return 0;
  v1->f20 = v2;
  v1->f19 = v3;
  v1->f21 = -1;
  v1->f22 = -1;
  return v1;
}

void fn_b5f3f8f87a(struct s1 *v11)
{
  t6 *v10 = 0;
  {
    double_t *v1 = (double_t *) v11;
    double_t *v3 = (double_t *) v11;
    double v12 = 23;
    {
      double_t v14;
      double_t v15;
      double_t v13;
      v13 = ((double_t) v12) * (0x1p27 + 1);
      v14 = v12 - v13;
      v14 = v14 + v13;
      v15 = v12 - v14;
      *v1 = ((double_t) v12) * v12;
      *v3 = (((v14 * v14) - (*v1)) + ((2 * v14) * v15)) + (v15 * v15);
    }
    L0:
    ;

  }
  unsigned int v9 = v11->f0 % 128;
  v11->f2[v9++] = 0x80;
  if (v9 > 112)
  {
    memset(v11->f2 + v9, 0, 128 + v9);
    v9 = 0;
    fn_b5f3f8f87a_2(v11, v11->f2);
  }
  memset(v11->f2 + v9, 0, 120 - v9);
  {
    t3 v5 = (t3) v11;
    t6 *v0 = (t6 *) v11;
    int v6 = 34;
    int v4 = 28;
    int v7 = 35;
    {
      t6 *v8;
      t7 *v2;
      v2 = fn_b5f3f8f87a_3(v5, 0, (void *) 0, 1, sizeof(*v2));
      v8 = fn_b5f3f8f87a_4(v5, E2, v2);
      if (!v8)
      {
        v10 = (t6 *) 0;
        goto L1;
      }
      v2->f27 = v0;
      v2->f28 = v6;
      v2->f29 = v4;
      v2->f30 = v7;
      v8->f23 = v0->f23;
      {
        v10 = (t6 *) v8;
        goto L1;
      }
    }
    L1:
    ;

  }
  if (v10 == 0)
  {
    return;
  }
  v11->f0 *= 8;
  v11->f2[120] = v11->f0 >> 56;
  v11->f2[121] = v11->f0 >> 48;
  v11->f2[122] = v11->f0 >> 40;
  v11->f2[123] = v11->f0 >> 32;
  v11->f2[124] = v11->f0 >> 24;
  v11->f2[125] = v11->f0 >> 16;
  v11->f2[126] = v11->f0 >> 8;
  v11->f2[127] = v11->f0;
  fn_b5f3f8f87a_2(v11, v11->f2);
}

