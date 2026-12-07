void fn_9da89cedfb(const t13 *v0, size_t *v7, size_t *v2)
{
  unsigned int v6;
  *v7 += 8;
  v6 = (*v2) + (*v7);
  v6 += v0->f24;
  if (v6 > 16384)
  {
    v6 = 16392;
  }
  {
    t15 *v1 = (t15 *) v7;
    const t16 *v4 = (const t16 *) v2;
    size_t v5 = 52;
    {
      if (v5 > 128)
      {
        fn_9da89cedfb_3(v1->f33, v4, v5);
        v4 = v1->f33;
        v5 = 64;
      }
      for (size_t v3 = 0; v3 < v5; v3++)
      {
        v1->f33[v3] = v4[v3] ^ 0x36;
      }

      {
        size_t v3 = v5;
        while (v3 < 128)
        {
          v1->f33[v3] = 0x36;
          v3++;
        }

      }
      fn_9da89cedfb_1(&v1->f34);
      fn_9da89cedfb_2(&v1->f34, v1->f33, 128);
    }
    L0:
    ;

  }
  *v2 = (*v7) + v6;
}

