extern "C" int DeleteThread(int);
extern "C" int TerminateThread(int);

struct SLOT {
    unsigned int id;
    unsigned char flagbytes[60];
};

class classTASK {
public:
    void kill(unsigned char Level);
};

void classTASK::kill(unsigned char Level)
{
    SLOT* slots = (SLOT*)this;
    unsigned int idx = (unsigned int)Level << 6;
    SLOT* entry = (SLOT*)(idx + (unsigned int)this);
    unsigned char* flag = &entry->flagbytes[0];
    if (*flag != 0) {
        *flag = 0;
        TerminateThread((int)entry->id);
        DeleteThread((int)entry->id);
    }
    return;
}
