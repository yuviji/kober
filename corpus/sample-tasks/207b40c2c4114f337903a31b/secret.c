static void fn_b8bdcd3f16_1(t75 *v2)
{
  size_t v0;
  size_t v1;
  v0 = 5;
  v1 = v2->f96 - v0;
  v2->f16.f27->f72(&v2->f16.f27, &v0, &v1);
  if ((v1 - v0) > v2->f97)
  {
    v1 = v0 + v2->f97;
  }
  v2->f103 = v0;
  v2->f104 = v1;
  v2->f105 = v0;
  if (v2->f106 == 2)
  {
    v2->f106 = 3;
  }
}

uint32_t fn_b8bdcd3f16(uint32_t *v6, const unsigned char *v12, unsigned int v7)
{
  {
    t75 *v11 = (t75 *) v12;
    size_t v9 = (size_t) v7;
    {
      v11->f104 = (v11->f103 += v9);
      if (v11->f103 == v11->f105)
      {
        fn_b8bdcd3f16_1(v11);
      }
    }
    L1:
    ;

  }
  {
    t2 *v3 = (t2 *) v12;
    const void *v4 = (const void *) v6;
    size_t v8 = (size_t) v7;
    {
      const unsigned char *v5;
      size_t v10;
      v5 = v4;
      v10 = v3->f12;
      if (v10 != 0)
      {
        size_t v2;
        v2 = (sizeof(v3->f11)) - v10;
        if (v2 > v8)
        {
          memcpy(v3->f11 + v10, v5, v8);
          v3->f12 = v10 + v8;
          goto L0;
        }
        memcpy(v3->f11 + v10, v5, v2);
        v5 += v2;
        v8 -= v2;
        (*v3->f8)->f7(v3->f8, v3->f9, v3->f11, sizeof(v3->f11));
      }
      v10 = v8 & 15;
      v8 -= v10;
      (*v3->f8)->f7(v3->f8, v3->f9, v5, v8);
      v5 += v8;
      memcpy(v3->f11, v5, v10);
      v3->f12 = v10;
    }
    L0:
    ;

  }
  uint32_t v0;
  int v1;
  v0 = 0;
  v1 = 0;
  for (; (v7--) > 0;)
  {
    v0 |= ((uint32_t) v12[v7]) << v1;
    v1 += 8;
    if (v1 >= 10)
    {
      *(v6++) = v0 & 0x1FFF;
      v0 >>= 13;
      v1 -= 13;
    }
  }

  return v0;
}

