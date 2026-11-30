
int chain(int a) {
  long b = (long)a * 7 + 3;
  double da = (double)(long)a, db = (double)b;
  double r = da * db - da;
  long ri;
  __builtin_memcpy(&ri, &r, 8);
  return (int)(ri ^ (ri >> 32));
}
