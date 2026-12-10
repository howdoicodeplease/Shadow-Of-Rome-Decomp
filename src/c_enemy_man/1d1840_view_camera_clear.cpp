class classEMNPC_CORE;
class classENEMY_MAN {
public:
    void view_camera_clear(classEMNPC_CORE* pEm);
};

void classENEMY_MAN::view_camera_clear(classEMNPC_CORE* pEm)
{
    unsigned int* self = (unsigned int*)this;

  if ((pEm == (void *)0x0) || (*(void **)(((char*)self + 0x394)) == pEm)) {
    *(unsigned int *)(((char*)self + 0x394)) = 0;
  }
  return;

}
