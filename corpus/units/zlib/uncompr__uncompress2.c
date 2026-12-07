typedef unsigned char Byte;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef Byte Bytef;
typedef uLong uLongf;
typedef void *voidpf;
typedef voidpf (*alloc_func)(voidpf opaque, uInt items, uInt size);
typedef void (*free_func)(voidpf opaque, voidpf address);
struct internal_state;
typedef struct z_stream_s
{
  Bytef *next_in;
  uInt avail_in;
  uLong total_in;
  Bytef *next_out;
  uInt avail_out;
  uLong total_out;
  char *msg;
  struct internal_state *state;
  alloc_func zalloc;
  free_func zfree;
  voidpf opaque;
  int data_type;
  uLong adler;
  uLong reserved;
} z_stream;
typedef z_stream *z_streamp;
extern int inflate(z_streamp strm, int flush);
extern int inflateEnd(z_streamp strm);
extern int inflateInit_(z_streamp strm, const char *version, int stream_size);
int uncompress2(Bytef *dest, uLongf *destLen, const Bytef *source, uLong *sourceLen)
{
  z_stream stream;
  int err;
  const uInt max = (uInt) (-1);
  uLong len;
  uLong left;
  Byte buf[1];
  len = *sourceLen;
  if (*destLen)
  {
    left = *destLen;
    *destLen = 0;
  }
  else
  {
    left = 1;
    dest = buf;
  }
  stream.next_in = (Bytef *) source;
  stream.avail_in = 0;
  stream.zalloc = (alloc_func) 0;
  stream.zfree = (free_func) 0;
  stream.opaque = (voidpf) 0;
  err = inflateInit_(&stream, "1.3.1", (int) (sizeof(z_stream)));
  if (err != 0)
    return err;
  stream.next_out = dest;
  stream.avail_out = 0;
  do
  {
    if (stream.avail_out == 0)
    {
      stream.avail_out = (left > ((uLong) max)) ? (max) : ((uInt) left);
      left -= stream.avail_out;
    }
    if (stream.avail_in == 0)
    {
      stream.avail_in = (len > ((uLong) max)) ? (max) : ((uInt) len);
      len -= stream.avail_in;
    }
    err = inflate(&stream, 0);
  }
  while (err == 0);
  *sourceLen -= len + stream.avail_in;
  if (dest != buf)
    *destLen = stream.total_out;
  else
    if (stream.total_out && (err == (-5)))
    left = 1;
  inflateEnd(&stream);
  return (err == 1) ? (0) : ((err == 2) ? (-3) : (((err == (-5)) && (left + stream.avail_out)) ? (-3) : (err)));
}

