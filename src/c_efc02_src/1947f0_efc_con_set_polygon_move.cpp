// Recovered from c_efc02_src.cpp: efc_con_set_polygon_move at 0x1947f0, 256 bytes.
// classEFC_CON_SET_POLYGON method cloned from efc_con_set_polygon_move_event (0x191650); same body, tail-calls efc_set_polygon_move. The only target difference is the method name.

#ifndef RECOVERED_EFC_CON_SET_POLYGON_MOVE_CPP
#define RECOVERED_EFC_CON_SET_POLYGON_MOVE_CPP

// Recovered from c_efc02_src.cpp: efc_con_set_polygon_move at 0x191650, 256 bytes.
// classEFC_CON_SET_POLYGON method: guard mp40, call func_190e90(this,m94,m95,&m50); a zero result sets m10 bit 15 and returns. Otherwise the method rechecks mp40, switches on (m95>>2)&3 == 3 and then m95&3: case 1 adds mp40+0xb0/0xb2 to mp90+0x28/0x2a into m48/m4a, case 3 uses mp40+0x48/0x4a. It clears m2d and tail-calls efc_set_polygon_move(this).

#ifndef RECOVERED_EFC_CON_SET_POLYGON_MOVE_EVENT_CPP
#define RECOVERED_EFC_CON_SET_POLYGON_MOVE_EVENT_CPP

class classEFC_CON_SET_POLYGON {
public:
    char pad0[0x10];
    unsigned short m10;
    char pad1[0x2d - 0x12];
    unsigned char m2d;
    char pad2[0x40 - 0x2e];
    void *mp40;
    char pad3[0x48 - 0x44];
    short m48;
    short m4a;
    char pad4[0x90 - 0x4c];
    void *mp90;
    unsigned char m94;
    unsigned char m95;

    void efc_con_set_polygon_move();
};

extern "C" int func_190e90(classEFC_CON_SET_POLYGON *, int, int, void *);
extern "C" void efc_set_polygon_move(classEFC_CON_SET_POLYGON *);

void classEFC_CON_SET_POLYGON::efc_con_set_polygon_move()
{
    if (mp40 == 0)
        goto tail;
    if (func_190e90(this, m94, m95, (void *)((char *)this + 0x50)) == 0) {
        m10 |= 0x8000;
        return;
    }
    if (mp40 == 0)
        goto tail;
    {
        unsigned char mode = m95;
        if (((mode >> 2) & 3) == 3) {
            switch (mode & 3) {
            case 1:
                m48 = *(short *)((char *)mp90 + 0x28)
                    + *(short *)((char *)mp40 + 0xb0);
                m4a = *(short *)((char *)mp90 + 0x2a)
                    + *(short *)((char *)mp40 + 0xb2);
                break;
            case 3:
                m48 = *(short *)((char *)mp90 + 0x28)
                    + *(short *)((char *)mp40 + 0x48);
                m4a = *(short *)((char *)mp90 + 0x2a)
                    + *(short *)((char *)mp40 + 0x4a);
                break;
            }
        }
        m2d = 0;
    }
tail:
    efc_set_polygon_move(this);
}

#endif

#endif
