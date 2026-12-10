class classEMNPC_CORE;
class classEMNPC_EX;

void Human_init(classEMNPC_EX* p);
void Human_init_last(classEMNPC_EX* p);
void em44_move(classEMNPC_EX* p);

class classEMNPC_CORE {
public:
    unsigned char pad0[0x50];
    int m50;
    unsigned char pad1[0x4d3 - 0x54];
    signed char m4d3;
    unsigned char pad2[0x698 - 0x4d4];
    void (*m698)(classEMNPC_EX*);
    unsigned char pad3[0x9a0 - 0x69c];
    int* m9a0;
};

void Em44_init(classEMNPC_CORE* pEm)
{
    Human_init((classEMNPC_EX*)pEm);
    pEm->m698 = em44_move;
    pEm->m50 |= 0x1040;
    Human_init_last((classEMNPC_EX*)pEm);
    int* p1 = *(int**)((char*)pEm + 0x9a0);
    int* p2 = *(int**)((char*)p1 + 0x3a4);
    int* p3 = *(int**)((char*)p2 + 4);
    if (*(unsigned char*)((char*)p3 + 1) == 0) {
        *(signed char*)((char*)pEm + 0x4d3) = -127;
    }
}
