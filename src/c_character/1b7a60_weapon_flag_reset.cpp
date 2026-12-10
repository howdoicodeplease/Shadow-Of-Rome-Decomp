typedef struct wep_no wep_no;
class classCHARACTER {
public:
    void weapon_flag_reset(int wep_no, unsigned long flag);
};

void classCHARACTER::weapon_flag_reset(int wep_no, unsigned long flag)
{
    unsigned int* self = (unsigned int*)this;

    int* slots = (int *)((char *)self + 0x51c);
    int iVar1 = slots[wep_no];
    if (iVar1 != 0) {
        *(unsigned long *)(iVar1 + 0x4e8) = *(unsigned long *)(iVar1 + 0x4e8) & ~flag;
    }
    return;
}
