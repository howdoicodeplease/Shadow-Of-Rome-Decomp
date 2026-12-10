#ifndef RECOVERED_C_DISPLAY_LIST_RESET_CPP
#define RECOVERED_C_DISPLAY_LIST_RESET_CPP

// Recovered from c_display_list.cpp: classDISPLAY_LIST::reset at 0x21ec60,
// 140 bytes.  Initializes the selected 336-byte QWORD OT (Dma_ot_init with
// 21 entries), then points the 20 mpEntry_point slots at consecutive QWORDs
// of that OT (16-byte stride).  mDisplay_list is `QWORD mDisplay_list[2][21]`
// where QWORD is the 16-byte union (declared as two 64-bit words); using
// `unsigned long` halves makes the wb_id stride 168 instead of 336 and breaks
// every address.  The loop is a plain `for (i = 0; i < 20; i++)`; MWCC
// unrolls it five-wide (dest += 20, source += 80).

struct QWORD {
    unsigned long long a;
    unsigned long long b;
};

class classDISPLAY_LIST {
public:
    QWORD mDisplay_list[2][21];
    unsigned long *mpEntry_point[21];

    void reset(unsigned int wb_id);
};

extern "C" void Dma_ot_init(QWORD *, int);

void classDISPLAY_LIST::reset(unsigned int wb_id)
{
    Dma_ot_init(mDisplay_list[wb_id], 21);
    for (int i = 0; i < 20; i++)
        mpEntry_point[i] = (unsigned long *)&mDisplay_list[wb_id][i];
}

#endif
