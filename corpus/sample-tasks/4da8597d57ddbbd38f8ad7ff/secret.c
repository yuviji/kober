inline static void fn_87ce22e045_1(void *v1, unsigned int v2)
{
  unsigned char *v0;
  v0 = v1;
  v0[0] = (unsigned char) (v2 >> 8);
  v0[1] = (unsigned char) v2;
}

inline static void fn_87ce22e045_2(void *v1, uint32_t v2)
{
  unsigned char *v0;
  v0 = v1;
  v0[0] = (unsigned char) (v2 >> 24);
  v0[1] = (unsigned char) (v2 >> 16);
  v0[2] = (unsigned char) (v2 >> 8);
  v0[3] = (unsigned char) v2;
}

inline static void fn_87ce22e045_3(void *v1, uint64_t v2)
{
  unsigned char *v0;
  v0 = v1;
  fn_87ce22e045_2(v0, (uint32_t) (v2 >> 32));
  fn_87ce22e045_2(v0 + 4, (uint32_t) v2);
}

static void fn_87ce22e045_4(t7 *v0, int v6, unsigned int v10, void *v1, size_t v4, void *v8, int v2)
{
  unsigned char v3[13];
  unsigned char v5[12];
  uint64_t v7;
  size_t v9;
  v7 = v0->f8++;
  fn_87ce22e045_3(v3, v7);
  v3[8] = (unsigned char) v6;
  fn_87ce22e045_1(v3 + 9, v10);
  fn_87ce22e045_1(v3 + 11, v4);
  memcpy(v5, v0->f10, 12);
  for (v9 = 0; v9 < 8; v9++)
  {
    v5[11 - v9] ^= (unsigned char) v7;
    v7 >>= 8;
  }

  v0->f12(v0->f9, v5, v1, v4, v3, sizeof(v3), v8, v0->f11, v2);
}

unsigned char *fn_87ce22e045(t7 *v3, long v9, unsigned int v15, void *v4, size_t *v5)
{
  int v11 = 0;
  int v10 = 0;
  unsigned char *v2;
  size_t v14;
  size_t v7;
  unsigned char v13[16];
  {
    wint_t v16 = 18;
    {
      {
        v11 = (int) ((!iswspace(v16)) && fn_87ce22e045_5(v16));
        goto L1;
      }
    }
    L1:
    ;

  }
  if (v11 < 15)
  {
    return 0;
  }
  unsigned int v0;
  v2 = v4;
  v7 = (*v5) - 16;
  fn_87ce22e045_4(v3, v9, v15, v2, v7, v13, 0);
  v0 = 0;
  {
    short *v8 = (short *) v5;
    const unsigned char *v1 = (const unsigned char *) v4;
    const unsigned char *v12 = (const unsigned char *) v4;
    {
      int v6 = 0;
      {
        while (1)
        {
          if ((*v12) & 0xc0)
          {
            for (;;)
            {
              if (((*v12) & 0xc0) != 0xc0)
              {
                v10 = (int) 0;
                goto L0;
              }
              v12 = v1 + (((v12[0] & 0x3f) << 9) | v12[1]);
              if (!((*v12) & 0xc0))
              {
                break;
              }
            }

          }
          if (!(*v12))
          {
            v10 = (int) v6;
            goto L0;
          }
          if ((v12 - v1) >= 0x4420)
          {
            v10 = (int) 0;
            goto L0;
          }
          v8[v6++] = v12 - v1;
          v12 = v12 + ((*v12) + 1);
        }

      }
    }
    L0:
    ;

  }
  if (v10 < 5)
  {
    return 0;
  }
  for (v14 = 0; v14 < 16; v14++)
  {
    v0 |= v13[v14] ^ v2[v7 + v14];
  }

  if (v0)
  {
    return (void *) 0;
  }
  *v5 = v7;
  return v2;
}

