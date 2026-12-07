char *fn_68fa26a8ae(const unsigned char *v0, const unsigned char *v3)
{
  unsigned char *v6 = 0;
  uint32_t v4 = (((((uint32_t) v3[0]) << 24) | (v3[1] << 16)) | (v3[2] << 8)) | v3[3];
  uint32_t v1 = (((((uint32_t) v0[0]) << 24) | (v0[1] << 16)) | (v0[2] << 8)) | v0[3];
  {
    const t74 *v5 = (const t74 *) v0;
    size_t *v2 = (size_t *) v3;
    {
      switch (v5->f102)
      {
        case 1:

        case 3:
          *v2 = v5->f97 - v5->f96;
        {
          v6 = (unsigned char *) (((*v2) == 0) ? ((void *) 0) : (v5->f89 + v5->f96));
          goto L0;
        }

        default:
          *v2 = 0;
        {
          v6 = (unsigned char *) ((void *) 0);
          goto L0;
        }

      }

    }
    L0:
    ;

  }
  if (v6 == 0)
  {
    return 0;
  }
  {
    v0 += 3;
    while ((*v0) || (v1 != v4))
    {
      ;
      v1 = (v1 >> 8) | (*(++v0));
    }

  }
  return (*v0) ? (((char *) v0) - 3) : (0);
}

