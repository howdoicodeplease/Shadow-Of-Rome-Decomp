class classEMNPC_CORE {
public:
    void fracture_set(int, int);
    void fracture_bit_set(int parts_bit, int cc_flag);
};

void classEMNPC_CORE::fracture_bit_set(int parts_bit, int cc_flag)
{
    for (int i = 0; i < 8; i++) {
        if (parts_bit & 1) {
            fracture_set(i, cc_flag);
        }
        parts_bit >>= 1;
    }
}
