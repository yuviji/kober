typedef unsigned char Byte;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef Byte Bytef;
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
typedef struct gz_header_s
{
  int text;
  uLong time;
  int xflags;
  int os;
  Bytef *extra;
  uInt extra_len;
  uInt extra_max;
  Bytef *name;
  uInt name_max;
  Bytef *comment;
  uInt comm_max;
  int hcrc;
  int done;
} gz_header;
typedef gz_header *gz_headerp;
extern int deflateEnd(z_streamp strm);
extern int deflateReset(z_streamp strm);
typedef unsigned char uch;
typedef uch uchf;
typedef unsigned short ush;
typedef unsigned long ulg;
extern char * const z_errmsg[10];
voidpf zcalloc(voidpf opaque, unsigned int items, unsigned int size);
void zcfree(voidpf opaque, voidpf ptr);
typedef struct ct_data_s
{
  union 
  {
    ush freq;
    ush code;
  } fc;
  union 
  {
    ush dad;
    ush len;
  } dl;
} ct_data;
typedef struct static_tree_desc_s static_tree_desc;
typedef struct tree_desc_s
{
  ct_data *dyn_tree;
  int max_code;
  const static_tree_desc *stat_desc;
} tree_desc;
typedef ush Pos;
typedef Pos Posf;
typedef unsigned int IPos;
typedef struct internal_state
{
  z_streamp strm;
  int status;
  Bytef *pending_buf;
  ulg pending_buf_size;
  Bytef *pending_out;
  ulg pending;
  int wrap;
  gz_headerp gzhead;
  ulg gzindex;
  Byte method;
  int last_flush;
  uInt w_size;
  uInt w_bits;
  uInt w_mask;
  Bytef *window;
  ulg window_size;
  Posf *prev;
  Posf *head;
  uInt ins_h;
  uInt hash_size;
  uInt hash_bits;
  uInt hash_mask;
  uInt hash_shift;
  long block_start;
  uInt match_length;
  IPos prev_match;
  int match_available;
  uInt strstart;
  uInt match_start;
  uInt lookahead;
  uInt prev_length;
  uInt max_chain_length;
  uInt max_lazy_match;
  int level;
  int strategy;
  uInt good_match;
  int nice_match;
  struct ct_data_s dyn_ltree[(2 * ((256 + 1) + 29)) + 1];
  struct ct_data_s dyn_dtree[(2 * 30) + 1];
  struct ct_data_s bl_tree[(2 * 19) + 1];
  struct tree_desc_s l_desc;
  struct tree_desc_s d_desc;
  struct tree_desc_s bl_desc;
  ush bl_count[15 + 1];
  int heap[(2 * ((256 + 1) + 29)) + 1];
  int heap_len;
  int heap_max;
  uch depth[(2 * ((256 + 1) + 29)) + 1];
  uchf *sym_buf;
  uInt lit_bufsize;
  uInt sym_next;
  uInt sym_end;
  ulg opt_len;
  ulg static_len;
  uInt matches;
  uInt insert;
  ush bi_buf;
  int bi_valid;
  ulg high_water;
} deflate_state;
int deflateInit2_(z_streamp strm, int level, int method, int windowBits, int memLevel, int strategy, const char *version, int stream_size)
{
  deflate_state *s;
  int wrap = 1;
  static const char my_version[] = "1.3.1";
  if (((version == 0) || (version[0] != my_version[0])) || (stream_size != (sizeof(z_stream))))
  {
    return -6;
  }
  if (strm == 0)
    return -2;
  strm->msg = 0;
  if (strm->zalloc == ((alloc_func) 0))
  {
    strm->zalloc = zcalloc;
    strm->opaque = (voidpf) 0;
  }
  if (strm->zfree == ((free_func) 0))
    strm->zfree = zcfree;
  if (level == (-1))
    level = 6;
  if (windowBits < 0)
  {
    wrap = 0;
    if (windowBits < (-15))
      return -2;
    windowBits = -windowBits;
  }
  else
    if (windowBits > 15)
  {
    wrap = 2;
    windowBits -= 16;
  }
  if ((((((((((memLevel < 1) || (memLevel > 9)) || (method != 8)) || (windowBits < 8)) || (windowBits > 15)) || (level < 0)) || (level > 9)) || (strategy < 0)) || (strategy > 4)) || ((windowBits == 8) && (wrap != 1)))
  {
    return -2;
  }
  if (windowBits == 8)
    windowBits = 9;
  s = (deflate_state *) (*strm->zalloc)(strm->opaque, 1, sizeof(deflate_state));
  if (s == 0)
    return -4;
  strm->state = (struct internal_state *) s;
  s->strm = strm;
  s->status = 42;
  s->wrap = wrap;
  s->gzhead = 0;
  s->w_bits = (uInt) windowBits;
  s->w_size = 1 << s->w_bits;
  s->w_mask = s->w_size - 1;
  s->hash_bits = ((uInt) memLevel) + 7;
  s->hash_size = 1 << s->hash_bits;
  s->hash_mask = s->hash_size - 1;
  s->hash_shift = ((s->hash_bits + 3) - 1) / 3;
  s->window = (Bytef *) (*strm->zalloc)(strm->opaque, s->w_size, 2 * (sizeof(Byte)));
  s->prev = (Posf *) (*strm->zalloc)(strm->opaque, s->w_size, sizeof(Pos));
  s->head = (Posf *) (*strm->zalloc)(strm->opaque, s->hash_size, sizeof(Pos));
  s->high_water = 0;
  s->lit_bufsize = 1 << (memLevel + 6);
  s->pending_buf = (uchf *) (*strm->zalloc)(strm->opaque, s->lit_bufsize, 4);
  s->pending_buf_size = ((ulg) s->lit_bufsize) * 4;
  if ((((s->window == 0) || (s->prev == 0)) || (s->head == 0)) || (s->pending_buf == 0))
  {
    s->status = 666;
    strm->msg = z_errmsg[(((-4) < (-6)) || ((-4) > 2)) ? (9) : (2 - (-4))];
    deflateEnd(strm);
    return -4;
  }
  s->sym_buf = s->pending_buf + s->lit_bufsize;
  s->sym_end = (s->lit_bufsize - 1) * 3;
  s->level = level;
  s->strategy = strategy;
  s->method = (Byte) method;
  return deflateReset(strm);
}

