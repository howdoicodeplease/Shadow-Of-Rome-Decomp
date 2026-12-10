class classPRIM_OT {
public:
    void clear();
};

void classPRIM_OT::clear()
{
    unsigned int* self = (unsigned int*)this;
  unsigned int *puVar1;
  unsigned int *p;
  unsigned int *end;
  puVar1 = *(unsigned int **)((int)self + (unsigned int)*(unsigned char*)0x4ea14a * 4);
  *(unsigned int **)(((char*)self + 8)) = puVar1;
  end = puVar1 + *(int *)(((char*)self + 0xc));
  p = puVar1;
  do {
    *p = (unsigned int)(p + 1);
    p = p + 1;
  } while (p != end);
  p[-1] = 0;
  return;
}
