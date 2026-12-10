// Recovered from c_cockpit.cpp: Item_sort at 0x209340, 240 bytes.
// Item_sort

#ifndef RECOVERED_ITEM_SORT_CPP
#define RECOVERED_ITEM_SORT_CPP

// classCOCKPIT::Item_sort at 0x209340 (240 bytes, c_cockpit.cpp).

struct ITEM_INFO {
    int m0;
    int m4;
    int m8;
    float mDist;
};

class classCOCKPIT {
public:
    unsigned char _pad_0[616];
    unsigned char mItem_num;   // +0x268
    unsigned char _pad_269[3];
    ITEM_INFO mItem[1];        // +0x26c
    void Item_sort(void);
};

void classCOCKPIT::Item_sort(void)
{
    float dist;
    unsigned char i;
    unsigned char cnt;
    unsigned char start;
    ITEM_INFO tmp;

    for (start = 0; start <= mItem_num - 1; start++) {
        dist = 10000.0f;
        cnt = 255;
        for (i = start; i < mItem_num - 1; i++) {
            if (!(dist <= mItem[i].mDist)) {
                dist = mItem[i].mDist;
                cnt = i;
            }
        }
        if (cnt != 255) {
            tmp = mItem[cnt];
            mItem[cnt] = mItem[start];
            mItem[start] = tmp;
        }
    }
}

#endif
