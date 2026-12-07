static unsigned int fn_a3aea75feb_1(unsigned int v0)
{
  v0 <<= 1;
  return v0 ^ (((unsigned int) (-((int) (v0 >> 8)))) & 0x11B);
}

inline static void fn_a3aea75feb_4(void *v1, unsigned int v2)
{
  unsigned char *v0;
  v0 = v1;
  v0[0] = (unsigned char) (v2 >> 8);
  v0[1] = (unsigned char) v2;
}

inline static void fn_a3aea75feb_5(void *v1, uint32_t v2)
{
  unsigned char *v0;
  v0 = v1;
  v0[0] = (unsigned char) (v2 >> 24);
  v0[1] = (unsigned char) (v2 >> 16);
  v0[2] = (unsigned char) (v2 >> 8);
  v0[3] = (unsigned char) v2;
}

inline static void fn_a3aea75feb_6(void *v1, uint64_t v2)
{
  unsigned char *v0;
  v0 = v1;
  fn_a3aea75feb_5(v0, (uint32_t) (v2 >> 32));
  fn_a3aea75feb_5(v0 + 4, (uint32_t) v2);
}

unsigned int fn_a3aea75feb(unsigned int v18)
{
  {
    long v1[64] = {0};
    t9 *v3 = (t9 *) v1;
    int v13 = 6;
    unsigned long v17 = (unsigned int) v18;
    void *v7 = (void *) v1;
    size_t v11 = (size_t) v18;
    void *v15 = (void *) v1;
    int v8 = (int) v18;
    {
      unsigned char v9[13];
      unsigned char v12[12];
      uint64_t v14;
      size_t v16;
      v14 = v3->f14++;
      fn_a3aea75feb_6(v9, v14);
      v9[8] = (unsigned char) v13;
      fn_a3aea75feb_4(v9 + 9, v17);
      fn_a3aea75feb_4(v9 + 11, v11);
      memcpy(v12, v3->f16, 12);
      {
        v16 = 1;
        if (v16 < 8)
        {
          do
          {
            v12[11 - v16] ^= (unsigned char) v14;
            v14 >>= 8;
            v16++;
          }
          while (v16 < 15);
        }
      }
      v3->f18(v3->f15, v12, v7, v11, v9, sizeof(v9), v15, v3->f17, v8);
    }
    L1:
    ;

  }
  unsigned int v19;
  {
    long v0[64] = {0};
    const t2 *v5 = (const t2 *) v0;
    void *v4 = (void *) v0;
    void *v2 = (void *) v0;
    void *v6 = (void *) v0;
    size_t v10 = 38;
    {
      fn_a3aea75feb_3(v5, v2, v6, v10);
      fn_a3aea75feb_2(v5, v4, v6, v10);
    }
    L0:
    ;

  }
  v19 = fn_a3aea75feb_1(v18);
  return (v18 ^ v19) ^ fn_a3aea75feb_1(fn_a3aea75feb_1(v19));
}

