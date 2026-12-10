class classCHARACTER {
public:
    unsigned char pad0[0x4e2];
    unsigned char m4e2;
    unsigned char pad1[0x4e8 - 0x4e3];
    void* mpWep_motion;
};

struct WEP_MOTION {
    short m0;
    unsigned short m2;
};

int Wep_motion_id_search(classCHARACTER* self, int id)
{
    WEP_MOTION* p = *(WEP_MOTION **)((char*)self + 0x4e8);
    int result = self->m4e2;
    if (p != 0) {
        for (;;) {
            if (p->m0 < 0) {
                result = p->m2;
                break;
            }
            if (id == p->m0) {
                result = p->m2;
                break;
            }
            p++;
        }
    }
    return result;
}
