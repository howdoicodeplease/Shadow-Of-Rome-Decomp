#ifndef RECOVERED_GET_ITEM_CPP
#define RECOVERED_GET_ITEM_CPP

// Recovered from c_cockpit.cpp: classITEM_DISP::get_item at 0x204b20, 36 bytes.
// Forwards to get_weapon when a work id is supplied.

class classITEM_DISP {
public:
    void get_item(unsigned int item_id, unsigned int item_work_id);
    void get_weapon(unsigned int item_id, unsigned int item_work_id);
};

void classITEM_DISP::get_item(unsigned int item_id, unsigned int item_work_id)
{
    if (item_work_id != 0) {
        get_weapon(item_id, item_work_id);
    }
}

#endif
