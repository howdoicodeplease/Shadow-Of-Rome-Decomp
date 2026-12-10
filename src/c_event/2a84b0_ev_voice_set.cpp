class classBGM_TASK {
public:
    void voice_start(unsigned char, short, unsigned short);
};

extern classBGM_TASK DAT_00555680;

class classEVENT {
public:
    int ev_voice_set();
    char pad0[0x284];
    unsigned int m284;
    char pad1[0x295 - 0x288];
    unsigned char m295;
    short m296;
    short m298;
    char pad2[0x2b0 - 0x29a];
    unsigned char *mp2b0;
};

int classEVENT::ev_voice_set()
{
    mp2b0 = mp2b0 + 1;
    unsigned char *p = mp2b0;
    int v = p[1] | (p[0] << 8);
    if ((m284 & 0x802) == 0) {
        unsigned char f = (unsigned char)(m295 ^ 1);
        m295 = f;
        if (f & 1) {
            m296 = (short)v;
            DAT_00555680.voice_start(1, (short)v, 0xffff);
        }
        else {
            m298 = (short)v;
            DAT_00555680.voice_start(2, (short)v, 0xffff);
        }
    }
    mp2b0 = mp2b0 + 2;
    return 1;
}
