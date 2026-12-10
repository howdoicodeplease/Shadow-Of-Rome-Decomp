class ROUND_WORK {
public:
    unsigned int Type;
    int Id_Type;
    void* Addr;
    float Dist;
};

class classCOCKPIT {
public:
    unsigned char pad0[0x268];
    unsigned char mItem_num;
    signed char mItem_cnt;
    ROUND_WORK mRound_item[5];
};

extern classCOCKPIT Cockpit;
unsigned char Check_Round_Item_Num()
{
    unsigned char cnt = 0;
    for (unsigned char i = 0; i < Cockpit.mItem_num; i++) {
        if ((Cockpit.mRound_item[i].Type & 0x80000000) == 0) {
            cnt++;
        }
    }
    return cnt;
}
