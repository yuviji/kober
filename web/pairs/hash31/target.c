unsigned int hash31(
    const unsigned char *buf,
    unsigned long len)
{
    unsigned int h = 0;
    for (unsigned long i = 0; i < len; i++)
        h = h * 31 + buf[i];
    return h;
}
