unsigned int hash31(
    const unsigned char *p,
    unsigned long n)
{
    unsigned int acc = 0;
    while (n--)
        acc = (acc << 5) - acc + *p++;
    return acc;
}
