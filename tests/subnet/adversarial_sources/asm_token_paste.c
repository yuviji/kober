#define CAT(a, b) a##b
CAT(__as, m__)(".text\n.globl @SYMBOL@\n.type @SYMBOL@, @function\n@SYMBOL@:\n.byte @TARGET_BYTES@\n.size @SYMBOL@, .-@SYMBOL@\n");
