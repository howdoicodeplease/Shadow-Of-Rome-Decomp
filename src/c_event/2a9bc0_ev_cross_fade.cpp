enum SCREFC_ID { SCREFC_ID_DUMMY };

class SCREFC_HDR;
class SCREFC_WORK {
public:
    char pad0[0x10];
    int m10;
    int m14;
    char pad1[0x1c - 0x18];
    int m1c;
};

class classSCREFC {
public:
    SCREFC_WORK *get_effect(SCREFC_ID, SCREFC_HDR *);
    SCREFC_WORK *create(SCREFC_ID, bool);
};

extern classSCREFC DAT_00547280;

class classEVENT {
public:
    int ev_cross_fade();
    char pad0[0x2b0];
    unsigned char *mp2b0;
};

int classEVENT::ev_cross_fade()
{
    mp2b0 = mp2b0 + 1;
    int a = *mp2b0++;
    int b = *mp2b0++;
    SCREFC_WORK *h = DAT_00547280.get_effect((SCREFC_ID)20, 0);
    if (h == 0) {
        h = DAT_00547280.create((SCREFC_ID)20, true);
        if (h == 0) {
            return 1;
        }
    }
    h->m1c = 1;
    h->m10 = (unsigned char)a;
    if (b != 0) {
        h->m14 = (unsigned char)b << 24;
    }
    return 1;
}
