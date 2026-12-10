extern "C" int retail_manager__11classSNDDRVFv(void*);
extern "C" void retail_route_se_ctrl__11classSNDSYSFv(void*);

class classSNDSYS {
public:
    void system();
};

void classSNDSYS::system()
{
    unsigned int* self = (unsigned int*)this;

  *(unsigned char *)(((char*)self + 0x3170)) = 0;
  retail_manager__11classSNDDRVFv((void*)(self));
  if (*(int *)(((char*)self + 0x3200)) != 0) {
    retail_route_se_ctrl__11classSNDSYSFv((void*)(self));
  }
  return;

}
