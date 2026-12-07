typedef unsigned long size_t;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef struct s1 t1;
struct s1
{
  size_t f0;
  uint32_t f1;
  void (*f2)(const t1 **);
  void (*f3)(const t1 **, const void *, size_t);
  void (*f4)(const t1 * const *, void *);
  uint64_t (*f5)(const t1 * const *, void *);
  void (*f6)(const t1 **, const void *, uint64_t);
};
extern const t1 d_7abf6afa4f_1;
typedef struct 
{
  const t1 *f7;
  unsigned char f8[64];
  uint64_t f9;
  uint32_t f10[4];
} t2;
extern const t1 d_7abf6afa4f_2;
typedef struct 
{
  const t1 *f7;
  unsigned char f8[64];
  uint64_t f9;
  uint32_t f10[5];
} t3;
extern const t1 d_7abf6afa4f_3;
typedef struct 
{
  const t1 *f7;
  unsigned char f8[64];
  uint64_t f9;
  uint32_t f10[8];
} t4;
extern const t1 d_7abf6afa4f_4;
typedef t4 t5;
extern const t1 d_7abf6afa4f_5;
typedef struct 
{
  const t1 *f7;
  unsigned char f8[128];
  uint64_t f9;
  uint64_t f10[8];
} t6;
extern const t1 d_7abf6afa4f_6;
typedef t6 t7;
typedef struct 
{
  const t1 *f7;
  unsigned char f8[64];
  uint64_t f9;
  uint32_t f11[4];
  uint32_t f12[5];
} t8;
typedef union 
{
  const t1 *f7;
  t2 f13;
  t3 f14;
  t4 f15;
  t5 f16;
  t6 f17;
  t7 f18;
  t8 f19;
} t9;
typedef struct 
{
  unsigned char f8[128];
  uint64_t f9;
  uint32_t f20[25];
  uint64_t f21[16];
  const t1 *f22[6];
} t10;
static void fn_7abf6afa4f_1(t10 *, int, const t1 *);
typedef void (*t11)(void *, const void *, const void *, size_t);
typedef struct 
{
  const t1 *f23;
  unsigned char f24[64];
  unsigned char f25[64];
} t12;
typedef struct s2 t13;
struct s2
{
  size_t f0;
  unsigned int f26;
  unsigned int f27;
  void (*f2)(const t13 **, const void *, size_t);
  void (*f28)(const t13 * const *, void *, void *, size_t);
};
typedef struct s3 t14;
struct s3
{
  size_t f0;
  unsigned int f26;
  unsigned int f27;
  void (*f2)(const t14 **, const void *, size_t);
  void (*f28)(const t14 * const *, void *, void *, size_t);
};
typedef struct s4 t15;
struct s4
{
  size_t f0;
  unsigned int f26;
  unsigned int f27;
  void (*f2)(const t15 **, const void *, size_t);
  uint32_t (*f28)(const t15 * const *, const void *, uint32_t, void *, size_t);
};
typedef struct s5 t16;
struct s5
{
  size_t f0;
  unsigned int f26;
  unsigned int f27;
  void (*f2)(const t16 **, const void *, size_t);
  void (*f29)(const t16 * const *, void *, void *, void *, size_t);
  void (*f30)(const t16 * const *, void *, void *, void *, size_t);
  void (*f31)(const t16 * const *, void *, void *, size_t);
  void (*f32)(const t16 * const *, void *, const void *, size_t);
};
typedef struct 
{
  const t13 *f7;
  uint32_t f33[60];
  unsigned int f34;
} t17;
typedef struct 
{
  const t14 *f7;
  uint32_t f33[60];
  unsigned int f34;
} t18;
typedef struct 
{
  const t15 *f7;
  uint32_t f33[60];
  unsigned int f34;
} t19;
typedef struct 
{
  const t16 *f7;
  uint32_t f33[60];
  unsigned int f34;
} t20;
typedef struct 
{
  const t13 *f7;
  uint32_t f33[60];
  unsigned int f34;
} t21;
typedef struct 
{
  const t14 *f7;
  uint32_t f33[60];
  unsigned int f34;
} t22;
typedef struct 
{
  const t15 *f7;
  uint32_t f33[60];
  unsigned int f34;
} t23;
typedef struct 
{
  const t16 *f7;
  uint32_t f33[60];
  unsigned int f34;
} t24;
typedef struct 
{
  const t13 *f7;
  uint32_t f33[60];
  unsigned int f34;
} t25;
typedef struct 
{
  const t14 *f7;
  uint32_t f33[60];
  unsigned int f34;
} t26;
typedef struct 
{
  const t15 *f7;
  uint32_t f33[60];
  unsigned int f34;
} t27;
typedef struct 
{
  const t16 *f7;
  uint32_t f33[60];
  unsigned int f34;
} t28;
typedef struct 
{
  const t13 *f7;
  uint64_t f33[30];
  unsigned int f34;
} t29;
typedef struct 
{
  const t14 *f7;
  uint64_t f33[30];
  unsigned int f34;
} t30;
typedef struct 
{
  const t15 *f7;
  uint64_t f33[30];
  unsigned int f34;
} t31;
typedef struct 
{
  const t16 *f7;
  uint64_t f33[30];
  unsigned int f34;
} t32;
typedef struct 
{
  const t13 *f7;
  union 
  {
    unsigned char f35[16 * 15];
  } f33;
  unsigned int f34;
} t33;
typedef struct 
{
  const t14 *f7;
  union 
  {
    unsigned char f35[16 * 15];
  } f33;
  unsigned int f34;
} t34;
typedef struct 
{
  const t15 *f7;
  union 
  {
    unsigned char f35[16 * 15];
  } f33;
  unsigned int f34;
} t35;
typedef struct 
{
  const t16 *f7;
  union 
  {
    unsigned char f35[16 * 15];
  } f33;
  unsigned int f34;
} t36;
typedef struct 
{
  const t13 *f7;
  union 
  {
    unsigned char f35[16 * 15];
  } f33;
  unsigned int f34;
} t37;
typedef struct 
{
  const t14 *f7;
  union 
  {
    unsigned char f35[16 * 15];
  } f33;
  unsigned int f34;
} t38;
typedef struct 
{
  const t15 *f7;
  union 
  {
    unsigned char f35[16 * 15];
  } f33;
  unsigned int f34;
} t39;
typedef struct 
{
  const t16 *f7;
  union 
  {
    unsigned char f35[16 * 15];
  } f33;
  unsigned int f34;
} t40;
typedef union 
{
  const t13 *f7;
  t17 f36;
  t21 f37;
  t25 f38;
  t29 f39;
  t33 f40;
  t37 f41;
} t41;
typedef union 
{
  const t14 *f7;
  t18 f36;
  t22 f37;
  t26 f38;
  t30 f39;
  t34 f40;
  t38 f41;
} t42;
typedef union 
{
  const t15 *f7;
  t19 f36;
  t23 f37;
  t27 f38;
  t31 f39;
  t35 f40;
  t39 f41;
} t43;
typedef union 
{
  const t16 *f7;
  t20 f36;
  t24 f37;
  t28 f38;
  t32 f39;
  t36 f40;
  t40 f41;
} t44;
typedef struct 
{
  const t13 *f7;
  uint32_t f33[96];
  unsigned int f34;
} t45;
typedef struct 
{
  const t14 *f7;
  uint32_t f33[96];
  unsigned int f34;
} t46;
typedef struct 
{
  const t13 *f7;
  uint32_t f33[96];
  unsigned int f34;
} t47;
typedef struct 
{
  const t14 *f7;
  uint32_t f33[96];
  unsigned int f34;
} t48;
typedef union 
{
  const t13 *f7;
  t45 f42;
  t47 f43;
} t49;
typedef union 
{
  const t14 *f7;
  t46 f44;
  t48 f38;
} t50;
typedef uint32_t (*t51)(const void *, const void *, uint32_t, void *, size_t);
typedef void (*t52)(const void *, const void *, void *, size_t, const void *, size_t, void *, t51, int);
typedef struct s6 t53;
struct s6
{
  size_t f0;
  void (*f2)(const t53 **, const void *, const void *, size_t);
  void (*f45)(const t53 **, void *, size_t);
  void (*f3)(const t53 **, const void *, size_t);
};
typedef struct 
{
  const t53 *f7;
  unsigned char f46[64];
  unsigned char f47[64];
  const t1 *f48;
} t54;
typedef struct 
{
  const void *f49;
  size_t f50;
} t55;
void fn_7abf6afa4f_2(void *, size_t, const void *, size_t, const char *, size_t, const t55 *);
void fn_7abf6afa4f_3(void *, size_t, const void *, size_t, const char *, size_t, const t55 *);
void fn_7abf6afa4f_4(void *, size_t, const void *, size_t, const char *, size_t, const t55 *);
typedef void (*t56)(void *, size_t, const void *, size_t, const char *, size_t, const t55 *);
typedef struct 
{
  unsigned char *f51;
  size_t f52;
  unsigned char *f53;
  size_t f54;
} t57;
typedef struct 
{
  uint32_t f55;
  unsigned char *f56;
  size_t f57;
  unsigned char *f58;
  size_t f59;
  unsigned char *f60;
  size_t f61;
  unsigned char *f62;
  size_t f63;
  unsigned char *f64;
  size_t f65;
} t58;
typedef uint32_t (*t59)(unsigned char *, size_t, const t57 *);
typedef uint32_t (*t60)(const unsigned char *, size_t, const unsigned char *, size_t, const t57 *, unsigned char *);
typedef uint32_t (*t61)(const unsigned char *, const unsigned char *, size_t, const t58 *, unsigned char *);
typedef struct 
{
  int f66;
  unsigned char *f58;
  size_t f59;
} t62;
typedef struct 
{
  int f66;
  unsigned char *f67;
  size_t f68;
} t63;
typedef struct 
{
  uint32_t f69;
  const unsigned char *(*f70)(int, size_t *);
  const unsigned char *(*f71)(int, size_t *);
  size_t (*f72)(int, size_t *);
  uint32_t (*f73)(unsigned char *, size_t, const unsigned char *, size_t, int);
  size_t (*f74)(unsigned char *, const unsigned char *, size_t, int);
  uint32_t (*f75)(unsigned char *, const unsigned char *, size_t, const unsigned char *, size_t, const unsigned char *, size_t, int);
} t64;
typedef size_t (*t65)(const t64 *, const t1 *, const void *, const t63 *, void *);
typedef uint32_t (*t66)(const t64 *, const void *, size_t, const t62 *, const void *, size_t);
typedef struct 
{
  unsigned char f76;
  union 
  {
    t57 f78;
    t62 f79;
  } f77;
} t67;
typedef struct 
{
  unsigned char *f49;
  size_t f50;
} t68;
typedef struct 
{
  t68 f80;
  unsigned int f81;
  t67 f82;
} t69;
typedef struct s7 t70;
struct s7
{
  size_t f0;
  void (*f83)(const t70 **, const char *);
  void (*f84)(const t70 **, uint32_t);
  void (*f85)(const t70 **, const unsigned char *, size_t);
  void (*f86)(const t70 **);
  unsigned int (*f87)(const t70 **);
  const t67 *(*f88)(const t70 * const *, unsigned int *);
};
typedef struct 
{
  const unsigned char *f89;
  char *f8;
  size_t f50;
  int f90;
} t71;
typedef struct 
{
  const t70 *f7;
  t67 f82;
  struct 
  {
    uint32_t *f60;
    uint32_t *f128;
    const unsigned char *f129;
  } f91;
  uint32_t f92[32];
  uint32_t f93[32];
  int f94;
  const char *f95;
  unsigned char f96;
  uint32_t f97;
  uint32_t f98;
  uint32_t f99;
  uint32_t f100;
  const unsigned char *f101;
  size_t f102;
  unsigned char f103[256];
  unsigned char f104[520];
  unsigned char f105[520];
  unsigned char f106;
  uint16_t f107;
  unsigned char f108;
  unsigned char f109[512];
  uint16_t f110;
  int16_t f111;
  const t69 *f112;
  size_t f113;
  unsigned char f114;
  t10 f115;
  unsigned char f116[64];
  unsigned char f117;
  const t1 *f118;
  t9 f119;
  unsigned char f120[64];
  unsigned char f121[64];
  unsigned char f122[64];
  t71 *f123;
  size_t f124;
  t60 f125;
  t66 f126;
  const t64 *f127;
} t72;
void fn_7abf6afa4f_5(t72 *, const t1 *, const t69 *, size_t);
static void fn_7abf6afa4f_6(t72 *, int, const t1 *);
static void fn_7abf6afa4f_7(t72 *, t60);
static void fn_7abf6afa4f_8(t72 *, const t64 *, t66);
typedef struct 
{
  unsigned char *f49;
  size_t f130;
} t73;
typedef struct s8 t74;
struct s8
{
  size_t f0;
  int (*f131)(const t74 * const *, size_t);
  unsigned char *(*f30)(const t74 **, int, unsigned int, void *, size_t *);
};
typedef struct s9 t75;
struct s9
{
  size_t f0;
  void (*f132)(const t75 * const *, size_t *, size_t *);
  unsigned char *(*f29)(const t75 **, int, unsigned int, void *, size_t *);
};
typedef struct 
{
  const t75 *f7;
} t76;
typedef struct s10 t77;
struct s10
{
  t74 f133;
  void (*f2)(const t77 **, const t14 *, const void *, size_t, const t1 *, const void *, size_t, size_t, const void *);
};
typedef struct s11 t78;
struct s11
{
  t75 f133;
  void (*f2)(const t78 **, const t13 *, const void *, size_t, const t1 *, const void *, size_t, size_t, const void *);
};
typedef struct 
{
  const t77 *f7;
  uint64_t f134;
  union 
  {
    const t14 *f7;
    t42 f139;
    t50 f140;
  } f135;
  t12 f32;
  size_t f136;
  unsigned char f137[16];
  int f138;
} t79;
typedef struct 
{
  const t78 *f7;
  uint64_t f134;
  union 
  {
    const t13 *f7;
    t41 f139;
    t49 f140;
  } f135;
  t12 f32;
  size_t f136;
  unsigned char f137[16];
  int f138;
} t80;
typedef struct s12 t81;
struct s12
{
  t74 f133;
  void (*f2)(const t81 **, const t15 *, const void *, size_t, t11, const void *);
};
typedef struct s13 t82;
struct s13
{
  t75 f133;
  void (*f2)(const t82 **, const t15 *, const void *, size_t, t11, const void *);
};
typedef struct 
{
  union 
  {
    const void *f143;
    const t81 *f144;
    const t82 *f4;
  } f7;
  uint64_t f134;
  union 
  {
    const t15 *f7;
    t43 f139;
  } f135;
  t11 f141;
  unsigned char f137[4];
  unsigned char f142[16];
} t83;
typedef struct s14 t84;
struct s14
{
  t74 f133;
  void (*f2)(const t84 **, t51, t52, const void *, const void *);
};
typedef struct s15 t85;
struct s15
{
  t75 f133;
  void (*f2)(const t85 **, t51, t52, const void *, const void *);
};
typedef struct 
{
  union 
  {
    const void *f143;
    const t84 *f144;
    const t85 *f4;
  } f7;
  uint64_t f134;
  unsigned char f77[32];
  unsigned char f137[12];
  t51 f145;
  t52 f146;
} t86;
typedef struct s16 t87;
struct s16
{
  t74 f133;
  void (*f2)(const t87 **, const t16 *, const void *, size_t, const void *, size_t);
};
typedef struct s17 t88;
struct s17
{
  t75 f133;
  void (*f2)(const t88 **, const t16 *, const void *, size_t, const void *, size_t);
};
typedef struct 
{
  union 
  {
    const void *f143;
    const t87 *f144;
    const t88 *f4;
  } f7;
  uint64_t f134;
  union 
  {
    const t16 *f7;
    t44 f139;
  } f135;
  unsigned char f137[4];
  size_t f147;
} t89;
typedef struct 
{
  unsigned char f148[32];
  unsigned char f149;
  uint16_t f150;
  uint16_t f151;
  unsigned char f152[48];
} t90;
typedef struct 
{
  int f94;
  unsigned char *f153;
  unsigned char *f154;
  size_t f155;
  size_t f156;
  uint16_t f157;
  unsigned char f158;
  unsigned char f159;
  size_t f160;
  size_t f161;
  size_t f162;
  size_t f163;
  size_t f164;
  size_t f165;
  unsigned char f166;
  unsigned char f167;
  unsigned char f168;
  unsigned char f169;
  unsigned char f170;
  uint16_t f171;
  uint16_t f172;
  union 
  {
    const t74 *f7;
    t79 f225;
    t83 f226;
    t86 f227;
    t89 f228;
  } f144;
  union 
  {
    const t75 *f7;
    t76 f229;
    t80 f225;
    t83 f226;
    t86 f227;
    t89 f228;
  } f4;
  unsigned char f173;
  t54 f174;
  int f175;
  int f176;
  uint16_t f177;
  uint16_t f178;
  uint16_t f179[48];
  unsigned char f180;
  char f95[256];
  unsigned char f181[32];
  unsigned char f182[32];
  t90 f183;
  unsigned char f184;
  unsigned char f185[133];
  unsigned char f186;
  unsigned char f187;
  unsigned char f188[24];
  uint32_t f81;
  struct 
  {
    uint32_t *f60;
    uint32_t *f128;
    const unsigned char *f129;
  } f91;
  uint32_t f92[32];
  uint32_t f93[32];
  unsigned char f103[512];
  unsigned char *f189;
  unsigned char *f190;
  unsigned char *f191;
  size_t f192;
  size_t f193;
  void (*f194)(void *);
  unsigned char f195;
  unsigned char f196;
  unsigned char f197;
  t10 f115;
  const t70 **f198;
  const t73 *f199;
  size_t f200;
  const unsigned char *f201;
  size_t f202;
  const char **f203;
  uint16_t f204;
  uint16_t f205;
  t56 f206;
  t56 f207;
  t56 f208;
  const t13 *f209;
  const t14 *f210;
  const t15 *f211;
  const t16 *f212;
  const t13 *f213;
  const t14 *f214;
  t11 f215;
  t51 f145;
  t52 f146;
  const t77 *f216;
  const t78 *f217;
  const t81 *f218;
  const t82 *f219;
  const t84 *f220;
  const t85 *f221;
  const t87 *f222;
  const t88 *f223;
  const t64 *f127;
  t60 f224;
  t66 f126;
} t91;
static void fn_7abf6afa4f_9(t91 *, unsigned int, unsigned int);
void fn_7abf6afa4f_10(t91 *, const uint16_t *, size_t);
static void fn_7abf6afa4f_11(t91 *, const t70 **);
static void fn_7abf6afa4f_12(t91 *, int, const t1 *);
static void fn_7abf6afa4f_13(t91 *, t56);
static void fn_7abf6afa4f_14(t91 *, t56);
static void fn_7abf6afa4f_15(t91 *, t56);
void fn_7abf6afa4f_16(t91 *);
void fn_7abf6afa4f_17(t91 *);
void fn_7abf6afa4f_18(t91 *);
void fn_7abf6afa4f_19(t91 *);
void fn_7abf6afa4f_20(t91 *);
static const t64 *fn_7abf6afa4f_21(t91 *);
void fn_7abf6afa4f_22(t91 *);
static t60 fn_7abf6afa4f_23(t91 *);
void fn_7abf6afa4f_24(t91 *);
static t66 fn_7abf6afa4f_25(t91 *);
typedef struct s19 t92;
typedef struct 
{
  int f230;
  int f231;
  const t73 *f199;
  size_t f200;
} t93;
typedef struct s18 t94;
struct s18
{
  size_t f0;
  void (*f232)(const t94 **);
  void (*f233)(const t94 **, size_t);
  void (*f234)(const t94 **, const unsigned char *, size_t);
  void (*f235)(const t94 **);
  void (*f236)(const t94 **);
  void (*f237)(const t94 **, const t92 *, uint32_t, t93 *);
  uint32_t (*f238)(const t94 **, unsigned char *, size_t *);
  size_t (*f239)(const t94 **, int, size_t, unsigned char *, size_t);
};
typedef struct 
{
  const t94 *f7;
  const t73 *f199;
  size_t f200;
  const t58 *f240;
  t61 f241;
} t95;
typedef struct 
{
  const t94 *f7;
  const t73 *f199;
  size_t f200;
  const t63 *f240;
  unsigned int f242;
  unsigned int f243;
  const t10 *f115;
  const t64 *f127;
  t65 f126;
} t96;
struct s19
{
  t91 f244;
  uint16_t f245;
  uint32_t f246;
  int f247;
  const t94 **f248;
  unsigned char f230;
  unsigned char f231;
  union 
  {
    const t94 *f7;
    t95 f251;
    t96 f252;
  } f249;
  t59 f250;
};
void fn_7abf6afa4f_26(t92 *);
void fn_7abf6afa4f_27(t92 *);
void fn_7abf6afa4f(t92 *, t72 *, const t69 *, size_t);
