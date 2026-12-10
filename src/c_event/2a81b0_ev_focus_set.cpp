// Recovered from c_event.cpp: ev_focus_set at 0x2a81b0, 292 bytes.
// group1 clean C

#ifndef RECOVERED_EV_FOCUS_SET_CPP
#define RECOVERED_EV_FOCUS_SET_CPP

// Recovered from c_event.cpp: classEVENT::ev_focus_set at 0x2a81b0, 292 bytes.
// Event command: focus <type> <near> <far>. Sets up the depth-of-field
// screen effect unless the event is being skipped.

struct SCREFC_HDR;

struct SCREFC_FOCUS {
    unsigned char _pad_0[3];
    unsigned char mOn;              // +0x03
    unsigned char _pad_4[0x10 - 0x4];
    float mNear;                    // +0x10
    float mFar;                     // +0x14
    unsigned int mType;             // +0x18
    unsigned int mColor;            // +0x1c
};

class classSCREFC {
public:
    SCREFC_FOCUS *get_effect(int, SCREFC_HDR *);
    SCREFC_FOCUS *create(int, bool);
};

extern classSCREFC DAT_00547280;

class classEVENT {
public:
    char pad0[0x284];
    unsigned int m284;              // +0x284
    char pad288[0x2b0 - 0x288];
    unsigned char *mp2b0;           // +0x2b0
    int ev_focus_set();
};

int classEVENT::ev_focus_set()
{
    unsigned char type;
    int near;
    int far;
    SCREFC_FOCUS *pFocus;

    mp2b0 = mp2b0 + 1;
    type = *mp2b0;
    mp2b0 = mp2b0 + 1;
    near = mp2b0[0] | (mp2b0[1] << 8) | (mp2b0[2] << 16) | (mp2b0[3] << 24);
    mp2b0 = mp2b0 + 4;
    far = mp2b0[0] | (mp2b0[1] << 8) | (mp2b0[2] << 16) | (mp2b0[3] << 24);
    mp2b0 = mp2b0 + 4;
    if ((m284 & 0x802) == 0) {
        pFocus = DAT_00547280.get_effect(3, 0);
        if (pFocus == 0) {
            pFocus = DAT_00547280.create(3, 1);
        }
        pFocus->mNear = near;
        pFocus->mFar = far;
        pFocus->mType = type;
        pFocus->mColor = 0x80808080;
        pFocus->mOn = 1;
    }
    return 1;
}

#endif
