class classMODEL {
public:
    unsigned char pad0[0x1c0];
    void parts_disp_right_hand(int status);
    void parts_disp_left_hand(int status);
};

class classWEAPON;

class classEMNPC_CORE {
public:
    unsigned char pad0[0x50];
    classMODEL mModel;
    unsigned char pad1[0x51c - 0x210];
    classWEAPON* mpWeapon[13];
    void special_hand_parts_set(int hand);
};

void classEMNPC_CORE::special_hand_parts_set(int hand)
{
    int status = (mpWeapon[hand] != 0) ? 1 : 2;
    switch (hand) {
    case 0:
        mModel.parts_disp_right_hand(status);
        break;
    case 1:
        mModel.parts_disp_left_hand(status);
        break;
    }
}
