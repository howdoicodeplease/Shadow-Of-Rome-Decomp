// Recovered from c_resource.cpp: demo_data_load at 0x13c030, 1356 bytes.
// demo_data_load: inline lang getter with ternary and two returns, switch on uchar cast

// Recovered from c_resource.cpp: demo_data_load at 0x13c030, 1356 bytes.
// classRESOURCE::demo_data_load: pick the demo file for a type/kind (language aware) and load it

#ifndef RECOVERED_DEMO_DATA_LOAD_CPP
#define RECOVERED_DEMO_DATA_LOAD_CPP

class classRESOURCE {
public:
    void demo_data_load(unsigned char demo_type, unsigned char demo_kind);
};

extern int DAT_00427af0[];
extern int DAT_00427b10[];
extern int DAT_00427b40[];
extern int DAT_00427ba0[];
extern int DAT_00427c30[];
extern int DAT_00427cc0[];
extern int DAT_00427d90[];
extern int DAT_00427dd0[];
extern int DAT_00427db0[];
extern int DAT_00427e10[];
extern int DAT_00427df0[];
extern int DAT_00427e30[];
extern int DAT_00427fd0[];
extern int DAT_00427f00[];
extern int DAT_00428170[];
extern int DAT_004280a0[];
extern int DAT_00427d30[];
extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551404;

extern "C" void resource_set(classRESOURCE *, int, unsigned char, char *);

inline int lang_get(void)
{
    int lang;

    if (!DAT_0055140f) {
        lang = (DAT_00551404 == 2) ? 1 : DAT_00551404;
        return lang;
    }
    return 2;
}

void classRESOURCE::demo_data_load(unsigned char demo_type, unsigned char demo_kind)
{
    int file_id;

    file_id = -1;
    switch (demo_type) {
    case 0:
        file_id = DAT_00427af0[demo_kind];
        break;
    case 1:
        file_id = DAT_00427b10[demo_kind];
        break;
    case 2:
        file_id = DAT_00427b40[demo_kind];
        break;
    case 3:
        file_id = DAT_00427ba0[demo_kind];
        break;
    case 4:
        file_id = DAT_00427c30[demo_kind];
        break;
    case 5:
        file_id = 290;
        break;
    case 6:
        switch (demo_kind) {
        case 0:
            file_id = 603;
            break;
        case 1:
            file_id = 610;
            break;
        case 2:
            switch ((unsigned char)lang_get()) {
            case 2:
                file_id = 604;
                break;
            case 1:
                file_id = 608;
                break;
            case 4:
                file_id = 606;
                break;
            case 5:
                file_id = 605;
                break;
            case 6:
                file_id = 609;
                break;
            case 7:
                file_id = 607;
                break;
            case 8:
                file_id = 608;
                break;
            }
            break;
        }
        break;
    case 7:
        file_id = 120;
        break;
    case 8:
        file_id = DAT_00427cc0[demo_kind];
        break;
    case 9:
        switch ((unsigned char)lang_get()) {
        case 2:
            file_id = 288;
            break;
        case 1:
            file_id = 288;
            break;
        case 4:
            file_id = 599;
            break;
        case 5:
            file_id = 598;
            break;
        case 6:
            file_id = 601;
            break;
        case 7:
            file_id = 600;
            break;
        case 8:
            file_id = 288;
            break;
        }
        break;
    case 10:
        file_id = 271;
        break;
    case 11:
        file_id = 278;
        break;
    case 12:
        switch ((unsigned char)lang_get()) {
        case 2:
            file_id = DAT_00427d90[demo_kind];
            break;
        case 1:
            file_id = DAT_00427d90[demo_kind];
            break;
        case 4:
            file_id = DAT_00427dd0[demo_kind];
            break;
        case 5:
            file_id = DAT_00427db0[demo_kind];
            break;
        case 6:
            file_id = DAT_00427e10[demo_kind];
            break;
        case 7:
            file_id = DAT_00427df0[demo_kind];
            break;
        case 8:
            file_id = DAT_00427d90[demo_kind];
            break;
        }
        break;
    case 13:
        switch ((unsigned char)lang_get()) {
        case 2:
            file_id = DAT_00427e30[demo_kind];
            break;
        case 1:
            file_id = DAT_00427e30[demo_kind];
            break;
        case 4:
            file_id = DAT_00427fd0[demo_kind];
            break;
        case 5:
            file_id = DAT_00427f00[demo_kind];
            break;
        case 6:
            file_id = DAT_00428170[demo_kind];
            break;
        case 7:
            file_id = DAT_004280a0[demo_kind];
            break;
        case 8:
            file_id = DAT_00427e30[demo_kind];
            break;
        }
        break;
    case 14:
        file_id = 98;
        break;
    case 15:
        file_id = DAT_00427d30[demo_kind];
        break;
    }
    if (file_id >= 0) {
        resource_set(this, file_id, 2, 0);
    }
}

#endif
