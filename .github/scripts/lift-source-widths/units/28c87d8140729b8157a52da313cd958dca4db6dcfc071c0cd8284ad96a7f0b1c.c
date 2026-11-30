
long long udivide(long long a, long long b) __attribute__((noinline));
int quotient(int a) {
  return (int)udivide((long long)(0xFFFFFFFF00000000ull ^ (unsigned)a),
                      (a & 0xFF) + 1);
}
long long udivide(long long a, long long b) {
  unsigned long long ua = (unsigned long long)a, ub = (unsigned long long)b;
  if (ub == 0)
    return 0;
  return (long long)(ua / ub);
}
