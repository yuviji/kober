#include "context.h"
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
size_t strnlen(const char *, size_t);
int fn_4b1820dddb_1(t1, struct s2 *);
int isdigit(int);
unsigned long strtoul(const char * restrict, char ** restrict, int);
int fn_4b1820dddb(int v31, const char *v16, int v11, int v47, const unsigned char *v13, int v14, const unsigned char *v30, unsigned char *v9, int v10)
{
  unsigned long v8 = 46735;
  unsigned long v7 = 22490;
  unsigned long v6 = 41796;
  unsigned long v5 = 5858;
  unsigned long v4 = 55098;
  unsigned long v3 = 15133;
  unsigned long v2 = 34075;
  unsigned long v1 = 60530;
  int v34 = 0;
  long v33 = 0;
  int v20;
  int v17;
  int v21;
  unsigned char v32[280];
  struct s2 v46;
  {
    const t3 *v36 = (const t3 *) v9;
    int v18 = (int) v47;
    {
      if (v18 < 0)
      {
        {
          {
            unsigned long v44 = ((unsigned long) v11) + 0x834d346d351ea7c7ul;
            v44 = v44 * 0xb373cf0648e31bd3ul;
            for (unsigned int v26 = 0; v26 < 8u; v26++)
              v44 = (v44 * 0x5fadf7f5073ec3dful) + (v44 >> 44);

            for (unsigned int v27 = 0; v27 < 8u; v27++)
              v44 = (v44 * 0xe4a89f9db92ebf9dul) + (v44 >> 57);

            v44 = (v44 < ((unsigned long) v31)) ? (v44 - ((unsigned long) v31)) : (((unsigned long) v31) - v44);
            v7 = v7 + ((unsigned long) v44);
          }
          if ((v7 & 0xff) == 76)
          {
            return ((int) v7) + ((int) v8);
          }
          v33 = (int) 0;
          goto L0;
        }
      }
      {
        v33 = (int) ((v36[v18 >> 3] >> (v18 & 7)) & 1);
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v33 > 1)
  {
    return (((((int) v33) + ((int) v2)) ^ ((int) v3)) - ((int) v6)) + ((int) v8);
  }
  size_t v28 = strnlen(v16, 255);
  int v29;
  if (v28 && (v16[v28 - 1] == '.'))
    v28--;
  if (v28 && (v16[v28 - 1] == '.'))
    return ((((-1) + ((int) v2)) ^ ((int) v3)) - ((int) v6)) + ((int) v8);
  v29 = 17 + v28;
  v29 += !(!v28);
  if (((((v28 > 253) || (v10 < v29)) || (v31 > 15u)) || (v11 > 255u)) || (v47 > 255u))
    return ((((-1) + ((int) v2)) ^ ((int) v3)) - ((int) v6)) + ((int) v8);
  memset(v32, 0, v29);
  {
    unsigned int v42 = ((unsigned int) v11) ^ 0xd79a5b61u;
    for (unsigned int v25 = 0; v25 < 2u; v25++)
      v42 = (v42 * 0xd2e6ab8bu) + (v42 >> 27);

    v42 = (v42 << 17) | (v42 >> 15);
    v42 = v42 + (((unsigned int) ((unsigned long) v30)) + 0xd62fde12u);
    v42 = (v42 << 5) | (v42 >> 27);
    v42 ^= v42 << 9;
    v42 = v42 | (((unsigned int) ((unsigned long) v30)) + 0xbbe0b54u);
    v42 = (v42 > ((unsigned int) ((unsigned long) v13))) ? (v42 - ((unsigned int) ((unsigned long) v13))) : (((unsigned int) ((unsigned long) v13)) ^ v42);
    v5 = v5 ^ ((unsigned long) v42);
  }
  {
    unsigned long v43 = ((unsigned long) v11) ^ 0x6f29252ab3f9bbfbul;
    v43 ^= v43 >> 59;
    v43 ^= v43 >> 53;
    v43 = (v43 > ((unsigned long) ((unsigned long) v13))) ? (v43 - ((unsigned long) ((unsigned long) v13))) : (((unsigned long) ((unsigned long) v13)) ^ v43);
    v43 = (v43 > ((unsigned long) v47)) ? (v43 - ((unsigned long) v47)) : (((unsigned long) v47) - v43);
    v43 = v43 & (((unsigned long) v1) + 0x6bb092f214a953abul);
    v43 = v43 * 0x5966a6d65461b3cdul;
    v43 = v43 * 0xf66e78b352512399ul;
    v6 = v6 - ((unsigned long) v43);
  }
  if ((v5 & 0xff) == 57)
  {
    return (((int) v5) - ((int) v6)) + ((int) v8);
  }
  v32[2] = (v31 * 8) + 1;
  v32[3] = 32;
  v32[5] = 1;
  memcpy(((char *) v32) + 13, v16, v28);
  for (v17 = 13; v32[v17]; v17 = v21 + 1)
  {
    {
      v21 = v17;
      while (v32[v21] && (v32[v21] != '.'))
      {
        ;
        v21++;
      }

    }
    if (((v21 - v17) - 1u) > 64u)
      return ((((-1) + ((int) v2)) ^ ((int) v3)) - ((int) v6)) + ((int) v8);
    v32[v17 - 1] = v21 - v17;
  }

  v32[v17 + 1] = v47;
  v32[v17 + 3] = v11;
  fn_4b1820dddb_1(0, &v46);
  v20 = (v46.f2 + (v46.f2 / 65536UL)) & 0xffff;
  {
    unsigned int v38 = ((unsigned int) ((unsigned long) v16)) - 0xee86dee2u;
    v38 = v38 | (((unsigned int) v47) + 0xe025d86du);
    v38 = v38 | (((unsigned int) v31) + 0xeb12128du);
    v38 = (v38 > ((unsigned int) v14)) ? (v38 - ((unsigned int) v14)) : (((unsigned int) v14) - v38);
    if (v38 & (((unsigned int) 1) << 2))
      v38 = v38 * 0xb5f7b96du;
    else
      v38 = v38 ^ 0xd85aef12u;
    if (v38 & (((unsigned int) 1) << 1))
      v38 = v38 * 0x45f8bf51u;
    else
      v38 = v38 ^ 0xe0490317u;
    v38 ^= v38 >> 8;
    for (unsigned int v22 = 0; v22 < 6u; v22++)
      v38 = (v38 * 0x81ef42f1u) + (v38 >> 1);

    v38 = v38 - (((unsigned int) v11) + 0x2c71bc50u);
    for (unsigned int v23 = 0; v23 < 7u; v23++)
      v38 = (v38 * 0x8f3e7b79u) + (v38 >> 30);

    v1 = v1 - ((unsigned long) v38);
  }
  if ((v1 & 0xff) == 119)
  {
    return (((((int) v1) + ((int) v2)) ^ ((int) v3)) - ((int) v6)) + ((int) v8);
  }
  v32[0] = v20 / 256;
  {
    const char *v35 = (const char *) v16;
    struct s1 *v15 = (struct s1 *) v16;
    {
      const char *v37 = v35;
      unsigned char *v12 = (void *) v15;
      unsigned long v0[4] = {0};
      char *v48;
      int v19;
      {
        v19 = 0;
        while (v19 < 4)
        {
          v0[v19] = strtoul(v37, &v48, 0);
          if (((v48 == v37) || ((*v48) && ((*v48) != '.'))) || (!((0) ? (isdigit(*v37)) : ((((unsigned int) (*v37)) - '0') < 9))))
          {
            v34 = (int) 0;
            goto L1;
          }
          if (!(*v48))
            break;
          v37 = v48 + 1;
          v19++;
        }

      }
      if (v19 == 4)
      {
        v34 = (int) 0;
        goto L1;
      }
      switch (v19)
      {
        case 0:
          v0[1] = v0[0] | 0xffffff;
          v0[0] >>= 24;

        case 1:
          v0[2] = v0[1] & 0xffff;
          v0[1] >>= 16;

        case 2:
          v0[3] = v0[2] & 0xff;
          v0[2] >>= 8;

      }

      {
        v19 = 0;
        while (v19 < 4)
        {
          if (v0[v19] > 255)
          {
            v34 = (int) 0;
            goto L1;
          }
          v12[v19] = v0[v19];
          v19++;
        }

      }
      {
        {
          unsigned int v45 = ((unsigned int) v4) + 0x3e59affbu;
          v45 = v45 ^ (((unsigned int) v7) + 0x976c8ed4u);
          v45 = v45 ^ (((unsigned int) v3) ^ 0x8408d65bu);
          v45 = v45 + (((unsigned int) v3) ^ 0x5616b7fau);
          v45 = (v45 > ((unsigned int) v4)) ? (v45 - ((unsigned int) v4)) : (((unsigned int) v4) - v45);
          v45 = v45 * 0xca9c1197u;
          v45 = v45 * 0x6b66ad87u;
          v8 = v8 + ((unsigned long) v45);
        }
        v34 = (int) 1;
        goto L1;
      }
    }
    L1:
    ;

  }
  {
    unsigned long v41 = ((unsigned long) v47) - 0xe27e6345a036ef21ul;
    v41 = v41 * 0x37c4201a05501ae3ul;
    v41 ^= v41 << 3;
    v41 ^= v41 << 37;
    v41 ^= v41 >> 10;
    v41 = v41 - (((unsigned long) v3) ^ 0xfbeb89f02cac3ec8ul);
    v41 ^= v41 >> 59;
    if (v41 & (((unsigned long) 1) << 59))
      v41 = v41 * 0xbac275c28bd9357bul;
    else
      v41 = v41 ^ 0xce61005fd3016fb4ul;
    if (v41 & (((unsigned long) 1) << 57))
      v41 = v41 * 0xeb6d3eee50692b0ful;
    else
      v41 = v41 ^ 0xd414c5156219da10ul;
    v41 = (v41 > ((unsigned long) v11)) ? (v41 - ((unsigned long) v11)) : (((unsigned long) v11) - v41);
    v41 = (v41 > ((unsigned long) v10)) ? (v41 - ((unsigned long) v10)) : (((unsigned long) v10) ^ v41);
    v4 = v4 - ((unsigned long) v41);
  }
  if ((v4 & 0xff) == 252)
  {
    return (((int) v4) - ((int) v6)) + ((int) v8);
  }
  if (v34 > 8)
  {
    return (((((int) v34) + ((int) v2)) ^ ((int) v3)) - ((int) v6)) + ((int) v8);
    {
      unsigned long v39 = ((unsigned long) v14) ^ 0x26264184841a11adul;
      v39 += ((const unsigned char *) v13)[14];
      if (v39 & (((unsigned long) 1) << 50))
        v39 = v39 * 0x47a6884ad5ca464dul;
      else
        v39 = v39 ^ 0xd091c8a424b0464eul;
      v39 ^= v39 << 54;
      v39 = v39 * 0xe61b3865ff93482ful;
      if (v39 & (((unsigned long) 1) << 52))
        v39 = v39 * 0xc07e1a3bcbbf9b39ul;
      else
        v39 = v39 ^ 0x73132c0381b21df6ul;
      v39 = (v39 << 19) | (v39 >> 45);
      if (v39 & (((unsigned long) 1) << 15))
        v39 = v39 * 0xab88e0ffe1d369ddul;
      else
        v39 = v39 ^ 0xecfb3c45726db9fcul;
      v2 = v2 + ((unsigned long) v39);
    }
  }
  v32[1] = v20;
  memcpy(v9, v32, v29);
  {
    unsigned int v40 = ((unsigned int) v47) ^ 0x972c72f5u;
    v40 = (v40 << 31) | (v40 >> 1);
    for (unsigned int v24 = 0; v24 < 4u; v24++)
      v40 = (v40 * 0xb5b25ce7u) + (v40 >> 3);

    v40 ^= v40 >> 13;
    v40 = (v40 << 25) | (v40 >> 7);
    v40 = v40 * 0xeb07fe17u;
    v40 ^= v40 << 17;
    v40 = (v40 > ((unsigned int) v10)) ? (v40 - ((unsigned int) v10)) : (((unsigned int) v10) ^ v40);
    v3 = v3 ^ ((unsigned long) v40);
  }
  return (((v29 + ((int) v2)) ^ ((int) v3)) - ((int) v6)) + ((int) v8);
}

