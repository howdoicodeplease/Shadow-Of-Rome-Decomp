class classCOLOSSEUM {
public:
    void battle_ctrl();
};

void classCOLOSSEUM::battle_ctrl()
{
    unsigned int* self = (unsigned int*)this;

  if (*(void **)(((char*)self + 0x28)) != (void *)0x0) {
    ((int (*)(void))*(void **)(((char*)self + 0x28)))();
  }
  return;

}
