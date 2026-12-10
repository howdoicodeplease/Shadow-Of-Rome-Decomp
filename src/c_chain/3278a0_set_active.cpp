class classCHAIN {
public:
    unsigned int low : 8;
    unsigned int high : 24;
    void set_active(unsigned char index, bool active);
};

void classCHAIN::set_active(unsigned char index, bool active)
{
    high &= ~(1 << index);
    high |= active << index;
}
