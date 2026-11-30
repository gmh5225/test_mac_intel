
int halfint(int a) {
  unsigned short u = (unsigned short)a;
  _Float16 h;
  __builtin_memcpy(&h, &u, sizeof h);
  return (int)h;
}
