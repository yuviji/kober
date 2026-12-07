typedef unsigned long uLong;
uLong adler32_combine_(uLong adler1, uLong adler2, long len2)
{
  unsigned long sum1;
  unsigned long sum2;
  unsigned int rem;
  if (len2 < 0)
    return 0xffffffffUL;
  len2 %= 65521U;
  rem = (unsigned int) len2;
  sum1 = adler1 & 0xffff;
  sum2 = rem * sum1;
  sum2 %= 65521U;
  sum1 += ((adler2 & 0xffff) + 65521U) - 1;
  sum2 += ((((adler1 >> 16) & 0xffff) + ((adler2 >> 16) & 0xffff)) + 65521U) - rem;
  if (sum1 >= 65521U)
    sum1 -= 65521U;
  if (sum1 >= 65521U)
    sum1 -= 65521U;
  if (sum2 >= (((unsigned long) 65521U) << 1))
    sum2 -= ((unsigned long) 65521U) << 1;
  if (sum2 >= 65521U)
    sum2 -= 65521U;
  return sum1 | (sum2 << 16);
}

