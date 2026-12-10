struct BATTLE_TAIL {
    char pad0[0x1b6];
    signed char flag;
    char pad1[1];
    short base;
    short result;
    short field1bc;
    char pad2[6];
    short* ptr;
};

class classENEMY_MAN {
public:
    void battle_manage_after();
};

void classENEMY_MAN::battle_manage_after()
{
    unsigned int* self = (unsigned int*)this;
    BATTLE_TAIL* hdr = (BATTLE_TAIL*)self;

    if ((hdr->flag != 0) && (hdr->ptr != (short *)0x0)) {
        hdr->result = *hdr->ptr + hdr->base;
        hdr->field1bc = *(short *)((char *)hdr->ptr + 2);
    }
    return;
}
