int Spline(int* z, int* x, int i, int d)
{
  int* pz = (int*)((char*)z + i * 4);
  int* px = (int*)((char*)x + i * 4);
  int z0 = pz[0];
  int z1 = pz[1];
  int x0 = px[0];
  int x1 = px[1];
  int diff = z1 - z0;
  int dshift = (d * diff) >> 8;
  int three = z0 * 3;
  int two = z0 * 2;
  int sum = two + z1;
  int dx = (x1 - x0) << 8;
  int term2 = dx - sum;
  int term1 = dshift + three;
  term1 = term1 >> 4;
  term1 = (d * term1) >> 4;
  term1 = term1 + term2;
  int v = term1 >> 4;
  v = v * d;
  v = v >> 12;
  return x0 + v;
}
