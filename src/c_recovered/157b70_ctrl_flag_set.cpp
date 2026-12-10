class classADJ_SCR {
public:
    void ctrl_flag_set(int no, int flag);
};

void classADJ_SCR::ctrl_flag_set(int no, int flag)
{
  int iVar1;
  iVar1 = *(int *)(((char*)this + 0x1c)) + no * 0x50;
  if ((*(int *)(((char*)this + 0x1c)) != 0) && (no < *(int *)(((char*)this + 0x18)))) {
    *(unsigned char *)(iVar1 + 2) |= (unsigned char)flag;
  }
  return;
}
