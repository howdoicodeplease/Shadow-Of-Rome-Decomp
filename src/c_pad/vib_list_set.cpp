#ifndef RECOVERED_C_PAD_VIB_LIST_SET_CPP
#define RECOVERED_C_PAD_VIB_LIST_SET_CPP

// Recovered from c_pad.cpp: classPAD::vib_list_set at 0x12cf00, 248 bytes.
// Fills a PAD_VIB_LIST slot (8 entries) with a vibration ramp from
// start_value<<8 to end_value<<8 over `time` ticks:
//
//   start = start_value << 8;
//   end   = end_value << 8;
//   add   = time ? (end - start) / time : 0;
//   first pass: use the first slot with Be_flag == 0;
//   second pass: otherwise replace the slot with the smallest Timer
//                (min starts at 32767, min_no at -1; -1 means "give up").
//
// Two ordering details matter: each fill writes Value, then Timer, then Add
// (Add lands in the branch delay), and the second pass assigns
// `pList = pList_top` *before* min/min_no, so the move precedes the
// daddiu/li pair.

class PAD_VIB_LIST {
public:
    unsigned char Be_flag;
    unsigned char padding;
    unsigned short Value;
    unsigned short Add;
    unsigned short Timer;
};

class classPAD {
public:
    void vib_list_set(PAD_VIB_LIST *pList_top, unsigned char start_value,
                      unsigned char end_value, unsigned short time);
};

void classPAD::vib_list_set(PAD_VIB_LIST *pList_top, unsigned char start_value,
                            unsigned char end_value, unsigned short time)
{
    PAD_VIB_LIST *pList;
    unsigned short start = start_value << 8;
    unsigned short end = end_value << 8;
    unsigned short add;
    unsigned short min;
    int min_no;
    int i;
    if (time != 0)
        add = (end - start) / time;
    else
        add = 0;
    for (pList = pList_top, i = 0; i < 8; i++, pList++) {
        if (pList->Be_flag == 0) {
            pList->Be_flag = 1;
            pList->Value = start;
            pList->Timer = time;
            pList->Add = add;
            return;
        }
    }
    pList = pList_top;
    min = 32767;
    min_no = -1;
    for (i = 0; i < 8; i++, pList++) {
        if (pList->Timer < min) {
            min = pList->Timer;
            min_no = i;
        }
    }
    if (min_no == -1)
        return;
    pList = &pList_top[min_no];
    pList->Be_flag = 1;
    pList->Value = start;
    pList->Timer = time;
    pList->Add = add;
}

#endif
