class classHEAP {
public:
    unsigned int get_left_space();
};

unsigned int classHEAP::get_left_space()
{
    int *piVar2;
    unsigned int uVar1;

    piVar2 = *(int **)(((char*)this + 4));
    uVar1 = 0;
    do {
        if (uVar1 < (unsigned int)piVar2[5]) {
            uVar1 = piVar2[5];
        }
        piVar2 = (int*)((int *)*piVar2);
    } while (piVar2 != (int *)0x0);
    return uVar1 << 4;
}
