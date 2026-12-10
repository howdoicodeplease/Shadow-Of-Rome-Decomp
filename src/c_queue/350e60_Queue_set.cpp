// Recovered from c_queue.cpp: Queue_set at 0x350e60, 232 bytes.
// exact; pQue=0 up front, break + single return

#ifndef RECOVERED_QUEUE_SET_CPP
#define RECOVERED_QUEUE_SET_CPP

struct QUEUE {
    unsigned char *addr;
    QUEUE *next;
    QUEUE *prev;
};

class classQUEUE {
public:
    unsigned int mNum;
    QUEUE mQue[65];
    QUEUE *Queue_set(unsigned char *addr);
};

QUEUE *classQUEUE::Queue_set(unsigned char *addr)
{
    int i;
    QUEUE *pQue;

    pQue = 0;
    if (mNum >= 64) {
        pQue = mQue[0].next;
        *pQue->addr = 1;
        pQue->next->prev = pQue->prev;
        pQue->prev->next = pQue->next;
        pQue->addr = 0;
        mNum--;
        pQue->addr = addr;
        pQue->next = &mQue[0];
        pQue->prev = mQue[0].prev;
        mQue[0].prev->next = pQue;
        mQue[0].prev = pQue;
        mNum++;
    } else {
    for (i = 1; i < 65; i++) {
        if (!mQue[i].addr) {
            pQue = &mQue[i];
            pQue->addr = addr;
            pQue->next = &mQue[0];
            pQue->prev = mQue[0].prev;
            mQue[0].prev->next = pQue;
            mQue[0].prev = pQue;
            mNum++;
            break;
        }
    }
    }
    return pQue;
}

#endif
