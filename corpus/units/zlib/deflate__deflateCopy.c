typedef unsigned long size_t;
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
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned char uch;
typedef uch uchf;
typedef unsigned short ush;
typedef unsigned long ulg;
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
static int deflateStateCheck(z_streamp strm)
{
  deflate_state *s;
  if (((strm == 0) || (strm->zalloc == ((alloc_func) 0))) || (strm->zfree == ((free_func) 0)))
    return 1;
  s = strm->state;
  if (((s == 0) || (s->strm != strm)) || ((((((((s->status != 42) && (s->status != 57)) && (s->status != 69)) && (s->status != 73)) && (s->status != 91)) && (s->status != 103)) && (s->status != 113)) && (s->status != 666)))
    return 1;
  return 0;
}

int deflateCopy(z_streamp dest, z_streamp source)
{
  deflate_state *ds;
  deflate_state *ss;
  if (deflateStateCheck(source) || (dest == 0))
  {
    return -2;
  }
  ss = source->state;
  memcpy((voidpf) dest, (voidpf) source, sizeof(z_stream));
  ds = (deflate_state *) (*dest->zalloc)(dest->opaque, 1, sizeof(deflate_state));
  if (ds == 0)
    return -4;
  dest->state = (struct internal_state *) ds;
  memcpy((voidpf) ds, (voidpf) ss, sizeof(deflate_state));
  ds->strm = dest;
  ds->window = (Bytef *) (*dest->zalloc)(dest->opaque, ds->w_size, 2 * (sizeof(Byte)));
  ds->prev = (Posf *) (*dest->zalloc)(dest->opaque, ds->w_size, sizeof(Pos));
  ds->head = (Posf *) (*dest->zalloc)(dest->opaque, ds->hash_size, sizeof(Pos));
  ds->pending_buf = (uchf *) (*dest->zalloc)(dest->opaque, ds->lit_bufsize, 4);
  if ((((ds->window == 0) || (ds->prev == 0)) || (ds->head == 0)) || (ds->pending_buf == 0))
  {
    deflateEnd(dest);
    return -4;
  }
  memcpy(ds->window, ss->window, (ds->w_size * 2) * (sizeof(Byte)));
  memcpy((voidpf) ds->prev, (voidpf) ss->prev, ds->w_size * (sizeof(Pos)));
  memcpy((voidpf) ds->head, (voidpf) ss->head, ds->hash_size * (sizeof(Pos)));
  memcpy(ds->pending_buf, ss->pending_buf, ds->lit_bufsize * 4);
  ds->pending_out = ds->pending_buf + (ss->pending_out - ss->pending_buf);
  ds->sym_buf = ds->pending_buf + ds->lit_bufsize;
  ds->l_desc.dyn_tree = ds->dyn_ltree;
  ds->d_desc.dyn_tree = ds->dyn_dtree;
  ds->bl_desc.dyn_tree = ds->bl_tree;
  return 0;
}

