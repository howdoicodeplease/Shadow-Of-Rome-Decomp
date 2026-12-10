struct ITEM_CARRY_INFO {
    unsigned char pad0;
    signed char id;
};

struct ITEM_SLOT {
    signed char active;
    signed char id;
    unsigned char pad[6];
};

class classCHARACTER {
public:
    unsigned char pad0[0x5b0];
    ITEM_SLOT items[4];
    void item_info_free(ITEM_CARRY_INFO* pInfo);
};

void classCHARACTER::item_info_free(ITEM_CARRY_INFO* pInfo)
{
    for (int i = 0; i < 4; i++) {
        if (items[i].active != 0 && items[i].id == pInfo->id) {
            items[i].active = 0;
            return;
        }
    }
}
