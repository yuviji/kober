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
extern int deflate(z_streamp strm, int flush);
extern int deflateEnd(z_streamp strm);
extern int deflateInit_(z_streamp strm, int level, const char *version, int stream_size);
int compress2(Bytef *dest, uLongf *destLen, const Bytef *source, uLong sourceLen, int level)
{
  z_stream stream;
  int err;
  const uInt max = (uInt) (-1);
  uLong left;
  left = *destLen;
  *destLen = 0;
  stream.zalloc = (alloc_func) 0;
  stream.zfree = (free_func) 0;
  stream.opaque = (voidpf) 0;
  err = deflateInit_(&stream, level, "1.3.1", (int) (sizeof(z_stream)));
  if (err != 0)
    return err;
  stream.next_out = dest;
  stream.avail_out = 0;
  stream.next_in = (Bytef *) source;
  stream.avail_in = 0;
  do
  {
    if (stream.avail_out == 0)
    {
      stream.avail_out = (left > ((uLong) max)) ? (max) : ((uInt) left);
      left -= stream.avail_out;
    }
    if (stream.avail_in == 0)
    {
      stream.avail_in = (sourceLen > ((uLong) max)) ? (max) : ((uInt) sourceLen);
      sourceLen -= stream.avail_in;
    }
    err = deflate(&stream, (sourceLen) ? (0) : (4));
  }
  while (err == 0);
  *destLen = stream.total_out;
  deflateEnd(&stream);
  return (err == 1) ? (0) : (err);
}

