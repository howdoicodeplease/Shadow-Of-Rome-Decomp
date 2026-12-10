extern "C" void retail_com_damage_change__14classCHARACTERFiii(void*, int, int, int);
extern "C" void retail_Call_dmg_se__FP14classCHARACTERUiUc(void*, int, int);

class classCHARACTER;
class classBURNCALL {
public:
    virtual void v0();
    virtual void v1();
    virtual void hit(int tag, int arg);
};

struct COM_BURN {
    char pad0[0x30];
    unsigned long flags;
    char pad1[0x21c - 0x38];
    classBURNCALL* obj;
    char pad2[0x270 - 0x220];
    unsigned short word270;
    char pad3[0x668 - 0x272];
    signed char flag668;
};

int Com_damage_female_gladiator_burn(classCHARACTER* pCom)
{
    COM_BURN* b = (COM_BURN*)pCom;
    switch (b->flag668) {
    case 0:
        b->flags = b->flags | 1;
        b->obj->hit(0xaa6, 0x40);
        b->word270 = 4;
        b->flag668 = b->flag668 + '\x01';
        retail_Call_dmg_se__FP14classCHARACTERUiUc((void*)(pCom), (int)(0xb00090d), (int)(0));
        retail_com_damage_change__14classCHARACTERFiii((void*)(pCom), (int)(0x28), (int)(1), (int)(-1));
        break;
    }
    b->flags = b->flags | 2;
    return 0;
}
