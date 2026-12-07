int *___errno_location(void);
typedef unsigned short uint16_t;
typedef enum __ns_sect
{
  ns_s_qd = 0,
  ns_s_zn = 0,
  ns_s_an = 1,
  ns_s_pr = 1,
  ns_s_ns = 2,
  ns_s_ud = 2,
  ns_s_ar = 3,
  ns_s_max = 4
} ns_sect;
typedef struct __ns_msg
{
  const unsigned char *_msg;
  const unsigned char *_eom;
  uint16_t _id;
  uint16_t _flags;
  uint16_t _counts[ns_s_max];
  const unsigned char *_sections[ns_s_max];
  ns_sect _sect;
  int _rrnum;
  const unsigned char *_msg_ptr;
} ns_msg;
unsigned int ns_get16(const unsigned char *);
int ns_skiprr(const unsigned char *, const unsigned char *, ns_sect, int);
int ns_initparse(const unsigned char *msg, int msglen, ns_msg *handle)
{
  int i;
  int r;
  handle->_msg = msg;
  handle->_eom = msg + msglen;
  if (msglen < ((2 + ns_s_max) * 2))
    goto bad;
  (void) (handle->_id = ns_get16((msg += 2) - 2));
  (void) (handle->_flags = ns_get16((msg += 2) - 2));
  for (i = 0; i < ns_s_max; i++)
    (void) (handle->_counts[i] = ns_get16((msg += 2) - 2));

  for (i = 0; i < ns_s_max; i++)
  {
    if (handle->_counts[i])
    {
      handle->_sections[i] = msg;
      r = ns_skiprr(msg, handle->_eom, i, handle->_counts[i]);
      if (r < 0)
        return -1;
      msg += r;
    }
    else
    {
      handle->_sections[i] = (void *) 0;
    }
  }

  if (msg != handle->_eom)
    goto bad;
  handle->_sect = ns_s_max;
  handle->_rrnum = -1;
  handle->_msg_ptr = (void *) 0;
  return 0;
  bad:
  *___errno_location() = 90;

  return -1;
}

