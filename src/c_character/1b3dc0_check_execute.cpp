// Recovered from c_character.cpp: check_execute at 0x1b3dc0, 256 bytes.
// small thread: check_execute

#ifndef RECOVERED_CHECK_EXECUTE_CPP
#define RECOVERED_CHECK_EXECUTE_CPP

// classCHARACTER::check_execute  0x1b3dc0  (256 bytes)  from c_character.cpp
// Starts a "check" action (examining or using something) unless one is
// already running. When an item is required it must be one of the four
// accepted items; using an item (kind 2) consumes it. Returns 1 when the
// check starts, 0 when one is already running and -1 for a wrong item.

class classSUB_TASK {
public:
    void item_use(unsigned char item);
};

extern classSUB_TASK DAT_00550140;

class classCHARACTER {
public:
    unsigned char _pad_0[0x5a0];
    unsigned char mCheck_model_no; // +0x5a0
    unsigned char mCheck_kind_no; // +0x5a1
    unsigned short mCheck_item_id; // +0x5a2
    classCHARACTER *mpCheck_char; // +0x5a4
    unsigned short mCheck_need_item[4]; // +0x5a8
    int check_execute(classCHARACTER *pChar, unsigned char model, unsigned char kind, unsigned short item);
};

int classCHARACTER::check_execute(classCHARACTER *pChar, unsigned char model, unsigned char kind, unsigned short item)
{
    int ret;
    int i;

    if (mCheck_kind_no) {
        ret = 0;
    } else {
        if (!item)
            goto ok;
        for (i = 0; i < 4; i++) {
            if (mCheck_need_item[i] == item)
                break;
        }
        if (i == 4)
            ret = -1;
        else
        ok:
            ret = 1;
    }
    switch (ret) {
    case 1:
        if (kind == 2)
            DAT_00550140.item_use(item);
        mCheck_model_no = model;
        mCheck_kind_no = kind;
        mCheck_item_id = item;
        mpCheck_char = pChar;
        ret = 1;
        break;
    }
    return ret;
}

#endif
