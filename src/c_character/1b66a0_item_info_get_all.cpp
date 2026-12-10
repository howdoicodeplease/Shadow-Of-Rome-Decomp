struct ITEM_CARRY_INFO {
    signed char active;
    signed char id;
    unsigned short field2;
    signed char field4;
    signed char field5;
    unsigned char field6;
    unsigned char field7;
};

struct ITEM_SLOT {
    signed char active;
    signed char id;
    unsigned short field2;
    signed char field4;
    signed char field5;
    unsigned char field6;
    unsigned char field7;
};

class classCHARACTER {
public:
    unsigned char pad0[0x5b0];
    ITEM_SLOT items[4];
    int item_info_get_all(ITEM_CARRY_INFO* pInfo);
};

int classCHARACTER::item_info_get_all(ITEM_CARRY_INFO* pInfo)
{
    int count = 0;
    int i;
    ITEM_CARRY_INFO* dst;

    for (i = 0; i < 4; i++) {
        if (items[i].active != 0) {
            dst = pInfo++;
            dst->active = *(volatile signed char *)(&items[i].active);
            dst->id = items[i].id;
            dst->field2 = items[i].field2;
            dst->field4 = items[i].field4;
            dst->field5 = items[i].field5;
            count++;
            unsigned char f6 = *(volatile unsigned char *)(&items[i].field6);
            unsigned char f7 = *(volatile unsigned char *)(&items[i].field7);
            dst->field6 = f6;
            dst->field7 = f7;
        }
    }
    return count;
}
