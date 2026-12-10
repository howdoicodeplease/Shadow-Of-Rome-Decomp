// Recovered from c_message.cpp: Item_mess_queue at 0x212ee0, 584 bytes.
// inline_miner clean C

#ifndef RECOVERED_ITEM_MESS_QUEUE_CPP
#define RECOVERED_ITEM_MESS_QUEUE_CPP

// Item_mess_queue at 0x212ee0 (c_message.cpp). Queues "got item" messages:
// a lead-in line by type, the item name, then the closing line.
// When DAT_0055140f is set the lines go to list 3, else list 0.

class classMESSAGE {
public:
    unsigned char _pad_0[0x4f12];
    short mQueue_num;               // +0x4f12
    int queue(short mess_id, unsigned char list_no, unsigned int flag);
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_0055140f;

extern "C" int mess_se_call(unsigned short);

#define ITEM_LIST (DAT_0055140f ? 3 : 0)

int Item_mess_queue(unsigned char item_id, int, unsigned int type)
{
    int ret;
    unsigned char lang;

    if (DAT_004f0830.mQueue_num > 11) {
        return -1;
    }
    lang = DAT_0055140f;
    switch (type) {
    case 0:
        mess_se_call(5);
        ret = DAT_004f0830.queue(656, ITEM_LIST, 2);
        ret = DAT_004f0830.queue(item_id, ITEM_LIST, 2);
        ret = DAT_004f0830.queue(675, ITEM_LIST, 0);
        break;
    case 1:
        ret = DAT_004f0830.queue(657, lang ? 3 : 0, 2);
        ret = DAT_004f0830.queue(item_id, ITEM_LIST, 2);
        ret = DAT_004f0830.queue(676, ITEM_LIST, 0);
        break;
    case 2:
        ret = DAT_004f0830.queue(658, lang ? 3 : 0, 2);
        ret = DAT_004f0830.queue(item_id, ITEM_LIST, 2);
        ret = DAT_004f0830.queue(677, ITEM_LIST, 0);
        break;
    case 3:
        ret = DAT_004f0830.queue(726, lang ? 3 : 0, 2);
        ret = DAT_004f0830.queue(item_id, ITEM_LIST, 2);
        ret = DAT_004f0830.queue(727, ITEM_LIST, 0);
        break;
    }
    return ret;
}

#endif
