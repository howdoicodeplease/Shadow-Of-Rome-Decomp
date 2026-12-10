extern unsigned char DAT_004bd318[];

class classCHARACTER {
public:
    int quick_shot_check(unsigned int key);
    char pad0[1];
    unsigned char f1;
    char pad1[0x5ea - 2];
    short timer;
    unsigned char a;
    unsigned char b;
    char pad2[0x6c2 - 0x5ee];
    unsigned char idx;
};

int classCHARACTER::quick_shot_check(unsigned int key)
{
    unsigned int uVar1 = 0;
    if (f1 == 0) {
        b = (key & *(unsigned int *)(DAT_004bd318 + idx * 0x3c)) != 0;
    }
    if (b != 0) {
        b = 0;
        if (a != 0) {
            a = a - 1;
        }
        uVar1 = uVar1 | 4;
    }
    short sVar2 = timer - 1;
    timer = sVar2;
    if (sVar2 == 0) {
        if (a == 0) {
            uVar1 = uVar1 | 1;
        }
        else {
            uVar1 = uVar1 | 2;
        }
    }
    return uVar1;
}
