class classCHARACTER {
public:
    void com_damage_hold_param_set(classCHARACTER* pChar, int flag, int type);
};

void classCHARACTER::com_damage_hold_param_set(classCHARACTER* pChar, int flag, int type)
{
    unsigned int* self = (unsigned int*)this;

  if ((*(unsigned long *)(((char*)pChar + 0x20)) & 0x420000000000000) == 0) {
    *(void **)(((char*)pChar + 0x484)) = self;
    *(char *)(((char*)pChar + 0x48c)) = (char)flag;
    *(char *)(((char*)pChar + 0x48d)) = (char)type;
    *(void **)(((char*)self + 0x484)) = pChar;
    *(unsigned long *)(((char*)self + 0x20)) = *(unsigned long *)(((char*)self + 0x20)) | 0x2000000000;
  }
  return;

}
