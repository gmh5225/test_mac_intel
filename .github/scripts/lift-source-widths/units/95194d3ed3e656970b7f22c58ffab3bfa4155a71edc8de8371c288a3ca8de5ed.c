
long udivide(long a, long b) __attribute__((noinline));
int quotient(int a) {
  return (int)udivide((long)(0xFFFFFFFF00000000ul ^ (unsigned)a),
                      (long)((a & 0xFF) + 1));
}
long udivide(long a, long b) {
  unsigned long ua = (unsigned long)a, ub = (unsigned long)b;
  if (ub == 0)
    return 0;
  return (long)(ua / ub);
}
