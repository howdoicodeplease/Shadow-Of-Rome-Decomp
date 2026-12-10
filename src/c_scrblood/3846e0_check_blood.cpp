// Recovered from c_scrblood.cpp: check_blood at 0x3846e0, 416 bytes.
// blood smear hit test

// Recovered from c_scrblood.cpp: check_blood at 0x3846e0, 492 bytes.
// Returns 1 when pos lies on a blood smear of the given type: first inside
// the bounding sphere of a smear, then inside the circle spanned by one of
// its quads (each quad's centre and radius taken from its 2nd and 3rd
// vertex). Quads come five to a chunk, and the chunks are linked.

#ifndef RECOVERED_CHECK_BLOOD_CPP
#define RECOVERED_CHECK_BLOOD_CPP

struct MOD_VERTEX {
    float x;
    float y;
    float z;
};

struct _SCRB_C_WK {
    _SCRB_C_WK *next;               // +0x00
    MOD_VERTEX vert[20];            // +0x04
};

struct _SCRB_P_WK {
    _SCRB_P_WK *next;               // +0x00
    _SCRB_C_WK *pChank;             // +0x04
    unsigned char _pad_8[0x15 - 0x8];
    unsigned char type;             // +0x15
    unsigned char _pad_16[0x18 - 0x16];
    int num;                        // +0x18
    unsigned char _pad_1c[0x20 - 0x1c];
    float center[3];                // +0x20
    float radius;                   // +0x2c
};

class classSCR_BLOOD {
public:
    unsigned char _pad_0[0x30];
    _SCRB_P_WK *pParts_top;         // +0x30
    int parts_num;                  // +0x34
    unsigned char check_blood(float *pos, unsigned char type);
};

unsigned char classSCR_BLOOD::check_blood(float *pos, unsigned char type)
{
    _SCRB_P_WK *pParts = pParts_top;
    _SCRB_C_WK *pChank;
    MOD_VERTEX *pVert;
    int i;
    int j;
    int k;

    for (i = 0; i < parts_num; i++) {
        if (pParts->type == type) {
            if ((pParts->center[0] - pos[0]) * (pParts->center[0] - pos[0]) +
                (pParts->center[1] - pos[1]) * (pParts->center[1] - pos[1]) +
                (pParts->center[2] - pos[2]) * (pParts->center[2] - pos[2]) <
                pParts->radius * pParts->radius) {
                pChank = pParts->pChank;
                for (j = 0, k = 0; j < pParts->num; j++, k++) {
                    if (k >= 5) {
                        k = 0;
                    }
                    pVert = &pChank->vert[k * 4 + 1];
                    {
                        float rx = 0.5f * (pVert[1].x - pVert[2].x);
                        float ry = 0.5f * (pVert[1].y - pVert[2].y);
                        float rz = 0.5f * (pVert[1].z - pVert[2].z);
                        float cy = 0.5f * (pVert[1].y + pVert[2].y) - pos[1];
                        float cx = 0.5f * (pVert[1].x + pVert[2].x) - pos[0];
                        float cz = 0.5f * (pVert[1].z + pVert[2].z) - pos[2];
                        if (cx * cx + cy * cy + cz * cz < rx * rx + ry * ry + rz * rz) {
                            return 1;
                        }
                    }
                    if (k == 4) {
                        if (pChank->next) {
                            pChank = pChank->next;
                        }
                    }
                }
            }
        }
        if (pParts->next) {
            pParts = pParts->next;
        }
    }
    return 0;
}

#endif
