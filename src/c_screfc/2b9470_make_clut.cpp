// Recovered from c_screfc.cpp: make_clut at 0x2b9470, 876 bytes.
// tooling clean C

#ifndef RECOVERED_MAKE_CLUT_CPP
#define RECOVERED_MAKE_CLUT_CPP

// classSCREFC::make_clut (0x2b9470): builds the object-id alpha CLUT from
// the ten alpha bytes of the effect.

class classSCREFC {
public:
    void make_clut(unsigned int *pClut, unsigned char *pObject_id);
};

void classSCREFC::make_clut(unsigned int *pClut, unsigned char *pObject_id)
{
    {
        unsigned int i;
        for (i = 0; i <= 128; i++)
            pClut[i] = pObject_id[6] << 24;
    }
    pClut[248] = pObject_id[0] << 24;
    pClut[249] = pObject_id[1] << 24;
    pClut[250] = pObject_id[2] << 24;
    pClut[251] = pObject_id[3] << 24;
    pClut[252] = pObject_id[4] << 24;
    pClut[253] = pObject_id[5] << 24;
    pClut[254] = pObject_id[6] << 24;
    pClut[255] = pObject_id[7] << 24;
    {
        unsigned int i;
        for (i = 60; i <= 118; i++)
            pClut[i | 0x80] = pObject_id[8] << 24;
    }
    {
        unsigned int i;
        for (i = 1; i <= 59; i++)
            pClut[i | 0x80] = pObject_id[9] << 24;
    }
}

#endif
