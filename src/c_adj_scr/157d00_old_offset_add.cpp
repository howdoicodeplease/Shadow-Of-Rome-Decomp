extern "C" void ext_00103220(int, int, int);

class classADJ_SCR {
public:
    void old_offset_add(float* add_ofs, int no);
};

void classADJ_SCR::old_offset_add(float* add_ofs, int no)
{
    unsigned int* self = (unsigned int*)this;
    int iVar1;

    iVar1 = *(int *)(((char*)self + 0x1c)) + no * 0x50;
    if ((*(int *)(((char*)self + 0x1c)) != 0) && (no < *(int *)(((char*)self + 0x18)))) {
        ext_00103220((int)(iVar1 + 0x30), (int)(iVar1 + 0x30), (int)(add_ofs));
    }
    return;
}
