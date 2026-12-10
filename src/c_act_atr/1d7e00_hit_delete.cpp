struct ACT_ATR_PARAM;

class classACT_ATR {
public:
    unsigned char pad[0x50];
    int hit_delete(ACT_ATR_PARAM* p);
};

int classACT_ATR::hit_delete(ACT_ATR_PARAM* p)
{
    unsigned char* e = (unsigned char*)this + 0x50;
    for (int i = 0; i < 64; i++) {
        if (e == (unsigned char*)p) {
            *e = 0;
            return 0;
        }
        e += 0x80;
    }
    return -1;
}
