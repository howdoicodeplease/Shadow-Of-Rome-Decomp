// Recovered from c_effect_common.cpp: call at 0x1ec620, 160 bytes.
// small thread clean C: EFC packet free->used list

#ifndef RECOVERED_CALL_CPP
#define RECOVERED_CALL_CPP

// classEFC_PCKT_SYS::call  0x1ec620  (160 bytes)  from c_effect_common.cpp
// Takes the first packet off the free list and appends it to the used list.
// `(short)(int)pckt_no` gives retail's dsll32/dsra32 re-extension before the
// first multiply; the assignment inside the if keeps the compare on the loaded
// next index.

struct EFC_PCKT_HEAD {
    short prev;
    short next;
};

class classEFC_PCKT_SYS {
public:
    char pad0[4];
    unsigned short size;
    char pad6[2];
    short use_top;
    short use_end;
    short free_top;
    short free_end;
    unsigned char buff[1];
    EFC_PCKT_HEAD *call(void);
};

EFC_PCKT_HEAD *classEFC_PCKT_SYS::call(void)
{
    unsigned char *pBuff = buff;
    unsigned int size;
    short pckt_no = free_top;
    EFC_PCKT_HEAD *pHead;

    if (pckt_no == -1)
        return 0;
    size = this->size;
    pHead = (EFC_PCKT_HEAD *)(pBuff + size * (short)(int)pckt_no);
    if ((free_top = pHead->next) == -1)
        free_end = -1;
    else
        ((EFC_PCKT_HEAD *)(pBuff + size * pHead->next))->prev = -1;
    if (use_top == -1) {
        pHead->prev = -1;
        use_top = use_end = pckt_no;
    } else {
        pHead->prev = use_end;
        ((EFC_PCKT_HEAD *)(pBuff + size * use_end))->next = pckt_no;
        use_end = pckt_no;
    }
    pHead->next = -1;
    return pHead;
}

#endif
