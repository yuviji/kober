static const struct 
{
  char c;
  const char *expansion;
} tre_macros[] = {{'t', "\t"}, {'n', "\n"}, {'r', "\r"}, {'f', "\f"}, {'a', "\a"}, {'e', "\033"}, {'w', "[[:alnum:]_]"}, {'W', "[^[:alnum:]_]"}, {'s', "[[:space:]]"}, {'S', "[^[:space:]]"}, {'d', "[[:digit:]]"}, {'D', "[^[:digit:]]"}, {0, 0}};
const char *tre_expand_macro(const char *s)
{
  int i;
  for (i = 0; tre_macros[i].c && (tre_macros[i].c != (*s)); i++)
    ;

  return tre_macros[i].expansion;
}

