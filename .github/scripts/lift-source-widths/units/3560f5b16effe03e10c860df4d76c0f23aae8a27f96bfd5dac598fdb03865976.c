
int chain(int a) {
  long long b = (long long)a * 7 + 3;
  double da = (double)a, db = (double)b;
  double r = da * db - da;
  long long ri;
  __builtin_memcpy(&ri, &r, sizeof ri);
  return (int)(ri ^ (ri >> 32));
}
