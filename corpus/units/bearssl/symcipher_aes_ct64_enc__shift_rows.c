typedef unsigned long uint64_t;
void shift_rows(uint64_t *q)
{
  int i;
  for (i = 0; i < 8; i++)
  {
    uint64_t x;
    x = q[i];
    q[i] = ((((((x & ((uint64_t) 0x000000000000FFFF)) | ((x & ((uint64_t) 0x00000000FFF00000)) >> 4)) | ((x & ((uint64_t) 0x00000000000F0000)) << 12)) | ((x & ((uint64_t) 0x0000FF0000000000)) >> 8)) | ((x & ((uint64_t) 0x000000FF00000000)) << 8)) | ((x & ((uint64_t) 0xF000000000000000)) >> 12)) | ((x & ((uint64_t) 0x0FFF000000000000)) << 4);
  }

}

