// Recovered from c_resource.cpp: res_man_entry at 0x13ad30, 240 bytes.
// exact; member inline check

#ifndef RECOVERED_RES_MAN_ENTRY_CPP
#define RECOVERED_RES_MAN_ENTRY_CPP

struct RES_ENT {
    unsigned char File_id;
    unsigned char Group;
    unsigned char Id;
    unsigned char Type;
};

class classRESOURCE {
public:
    char pad0[0x320];
    RES_ENT mEnt[14][256];
    unsigned int mNum[14];
    int res_man_entry(unsigned char res_type, unsigned char File_id, unsigned char Group, unsigned char Id, unsigned char Type);
    int res_man_check(unsigned char res_type, unsigned char File_id, unsigned char Group, unsigned char Id, unsigned char Type)
    {
        unsigned int i;

        if (res_type < 14 && mNum[res_type] < 255) {
        for (i = 0; i < mNum[res_type]; i++) {
            if (mEnt[res_type][i].File_id == File_id && mEnt[res_type][i].Group == Group &&
                mEnt[res_type][i].Id == Id && mEnt[res_type][i].Type == Type)
                return -2;
        }
        return 0;
        }
        return -1;
    }
};

int classRESOURCE::res_man_entry(unsigned char res_type, unsigned char File_id, unsigned char Group, unsigned char Id, unsigned char Type)
{
    int num;

    num = res_man_check(res_type, File_id, Group, Id, Type);
    if (!num) {
        mNum[res_type]++;
        num = mNum[res_type];
        mEnt[res_type][num - 1].File_id = File_id;
        mEnt[res_type][num - 1].Group = Group;
        mEnt[res_type][num - 1].Id = Id;
        mEnt[res_type][num - 1].Type = Type;
    }
    return num;
}

#endif
