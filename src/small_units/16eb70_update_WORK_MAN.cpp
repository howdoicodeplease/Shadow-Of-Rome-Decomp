// update  0x16eb70  (116 B)  from work_man.cpp
// Copies the 32-byte block at +0x80 to +0xa0 for one slot (when no >= 0)
// or for all 16 slots (no < 0), stride 0x40.  Verified byte-exact.

extern "C" int ext_00125ba0(int, int, int);

class classWORK_MAN {
public:
    void update(int);
};

void classWORK_MAN::update(int no)
{
    char *base = (char *)this;
    if (no < 0) {
        for (int i = 0; i < 16; i++)
            ext_00125ba0((int)(base + 0xa0 + i * 0x40),
                         (int)(base + 0x80 + i * 0x40), 32);
    } else {
        ext_00125ba0((int)(base + 0xa0 + no * 0x40),
                     (int)(base + 0x80 + no * 0x40), 32);
    }
}
