
struct node {
  int v;
  const struct node *next;
};
static const struct node n4 = {0x5eed1234, 0};
static const struct node n3 = {40, &n4};
static const struct node n2 = {30, &n3};
static const struct node n1 = {20, &n2};
static const struct node n0 = {10, &n1};
int gchain(int a) {
  unsigned s = (unsigned)a | 1u;
  long long acc = 0;
  for (int i = 0; i < 128; i++) {
    s = s * 1103515245u + 12345u;
    const struct node *q = &n0;
    int steps = (int)((s >> 4) & 7u);
    while (steps-- > 0 && q->next)
      q = q->next;
    acc += q->v;
    acc ^= acc >> 5;
  }
  return (int)acc;
}
