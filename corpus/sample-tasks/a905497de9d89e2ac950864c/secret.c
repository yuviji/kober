inline static const t4 *fn_ac79517a38_1(const t13 *v0, int v1)
{
  return v0->f26[v1 - 1];
}

t1 fn_ac79517a38(t3 *v2, t1 v0, t1 v1, t1 *v14, t1 *v5)
{
  size_t v12 = 0;
  t1 v15;
  t1 v16;
  t1 v17;
  {
    t94 *v3 = (t94 *) v2;
    void *v4 = (void *) v2;
    long v6 = (int) v1;
    const void *v13 = (const void *) v5;
    size_t v10 = (size_t) v0;
    {
      const t4 *v8;
      t12 v7;
      if (v6 == 1)
      {
        unsigned char v19[36];
        v8 = fn_ac79517a38_1(&v3->f215.f167, 1);
        if (v8 == ((void *) 0))
        {
          {
            v12 = (size_t) 0;
            goto L0;
          }
        }
        v8->f6(&v7.f11);
        v8->f7(&v7.f11, v13, v10);
        v8->f8(&v7.f11, v19);
        v8 = fn_ac79517a38_1(&v3->f215.f167, 2);
        if (v8 == ((void *) 0))
        {
          {
            v12 = (size_t) 0;
            goto L0;
          }
        }
        v8->f6(&v7.f11);
        v8->f7(&v7.f11, v13, v10);
        v8->f8(&v7.f11, v19 + 16);
        memcpy(v4, v19, 36);
        {
          v12 = (size_t) 36;
          goto L0;
        }
      }
      else
      {
        v8 = fn_ac79517a38_1(&v3->f215.f167, v6);
        if (v8 == ((void *) 0))
        {
          {
            v12 = (size_t) 0;
            goto L0;
          }
        }
        v8->f6(&v7.f11);
        v8->f7(&v7.f11, v13, v10);
        v8->f8(&v7.f11, v4);
        {
          v12 = (size_t) ((v8->f5 >> 8) & 0x7F);
          goto L0;
        }
      }
    }
    L0:
    ;

  }
  ;
  t1 v18;
  t1 *v11 = v14;
  for (;;)
  {
    v0 ^= v2->f0.f2[0];
    for (int v9 = 0; v9 < 16; v9 += 2)
    {
      v15 = v0 & 0xFF;
      v16 = v0 >> 8;
      v16 &= 0xFF;
      v17 = v0 >> 16;
      v17 &= 0xFF;
      v18 = v0 >> 24;
      v15 = v2->f0.f3[3][v15];
      v16 = v2->f0.f3[2][v16];
      v17 = v2->f0.f3[1][v17];
      v17 += v2->f0.f3[0][v18];
      v17 ^= v16;
      v1 ^= v2->f0.f2[v9 + 1];
      v17 += v15;
      v1 ^= v17;
      ;
      v15 = v1 & 0xFF;
      v16 = v1 >> 8;
      v16 &= 0xFF;
      v17 = v1 >> 16;
      v17 &= 0xFF;
      v18 = v1 >> 24;
      v15 = v2->f0.f3[3][v15];
      v16 = v2->f0.f3[2][v16];
      v17 = v2->f0.f3[1][v17];
      v17 += v2->f0.f3[0][v18];
      v17 ^= v16;
      v0 ^= v2->f0.f2[(v9 + 1) + 1];
      v17 += v15;
      v0 ^= v17;
      ;
    }

    v18 = v1;
    v1 = v0;
    v0 = v18 ^ v2->f0.f2[16 + 1];
    *(v11++) = v0;
    *(v11++) = v1;
    if (!(v11 < v5))
    {
      break;
    }
  }

  return v0 - ((t1) v12);
}

