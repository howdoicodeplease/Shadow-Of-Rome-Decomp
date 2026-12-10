class classCHARACTER {
public:
    int com_wep_ex_motion_calc(int a1);
};

int classCHARACTER::com_wep_ex_motion_calc(int a1)
{
    int p1 = *(int *)(((char*)this + 0x520));
    int p2 = *(int *)(((char*)this + 0x51c));

    if (p1 != 0) {
        return 1;
    }
    if (a1 == 0 && p2 != 0 &&
        (*(unsigned long *)(((char*)p2 + 0x4e8)) & 3) == 3) {
        return -1;
    }
    return 0;
}
