// Recovered from area05f.cpp: area05f_set_screfc at 0x40b670, 364 bytes.
// small thread clean C

#ifndef RECOVERED_AREA05F_SET_SCREFC_CPP
#define RECOVERED_AREA05F_SET_SCREFC_CPP

// area05f_set_screfc  0x40b670  (364 bytes)  from area05f.cpp
// Finds the two screen effect headers of one type (flag byte +2 == 1 and
// == 0), marks the first as on and the second as off, and copies both into
// the caller's buffers with the size of that effect type.  Returns 0 when
// either header is missing, else 1.

class classSCREFC;

enum SCREFC_ID {
    SCREFC_ID_0 = 0,
    SCREFC_ID_FOG = 5,
    SCREFC_ID_GLARE = 13,
    SCREFC_ID_LENS = 14,
    SCREFC_ID_MAX = 255
};

struct SCREFC_HDR {
    unsigned char _pad_0[2];
    unsigned char m2;               // +0x2
    unsigned char m3;               // +0x3
};

class classSCREFC {
public:
    SCREFC_HDR *get_effect(SCREFC_ID id, SCREFC_HDR *pPrev);
};

extern classSCREFC DAT_00547280;

extern "C" void *memcpy(void *, const void *, unsigned int);

unsigned char area05f_set_screfc(SCREFC_HDR *pScrefc1, SCREFC_HDR *pScrefc2, SCREFC_ID scr_type)
{
    SCREFC_HDR *pScr1;
    SCREFC_HDR *pScr2;
    SCREFC_HDR *temp;
    unsigned char result;

    temp = 0;
    result = 0;
    do {
        temp = DAT_00547280.get_effect(scr_type, temp);
        if (temp) {
            if (temp->m2 == 1) {
                pScr1 = temp;
                result |= 1;
            } else if (temp->m2 == 0) {
                pScr2 = temp;
                result |= 2;
            }
        } else {
            return 0;
        }
    } while (result != 3);
    pScr1->m3 = 1;
    pScr2->m3 = 0;
    switch ((unsigned char)scr_type) {
    case SCREFC_ID_FOG:
        memcpy(pScrefc1, pScr1, 152);
        memcpy(pScrefc2, pScr2, 152);
        break;
    case SCREFC_ID_GLARE:
        memcpy(pScrefc1, pScr1, 144);
        memcpy(pScrefc2, pScr2, 144);
        break;
    case SCREFC_ID_LENS:
        memcpy(pScrefc1, pScr1, 432);
        memcpy(pScrefc2, pScr2, 432);
        break;
    }
    return 1;
}

#endif
