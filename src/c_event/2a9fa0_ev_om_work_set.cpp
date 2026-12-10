class WORK_INIT_TBL;
class classWORK_MAN {
public:
    void pack_malloc(WORK_INIT_TBL *);
};
class classWEAPON_MAN {
public:
    void wep_set_by_file(int);
};

extern classWORK_MAN DAT_004e69e0;
extern classWEAPON_MAN DAT_005558d0;

void *Search_area_info_tbl_d(unsigned short);

class classEVENT {
public:
    int ev_om_work_set();
    char pad0[0x2b0];
    unsigned char *mp2b0;
};

int classEVENT::ev_om_work_set()
{
    mp2b0 = mp2b0 + 1;
    unsigned char *p = mp2b0;
    unsigned short id = (unsigned short)(p[0] | (p[1] << 8));
    if ((id & 0x8000) == 0) {
        void *r = Search_area_info_tbl_d(id);
        if (r != 0) {
            WORK_INIT_TBL *t = *(WORK_INIT_TBL **)((char *)r + 4);
            if (t != 0) {
                DAT_004e69e0.pack_malloc(t);
            }
        }
    }
    else {
        DAT_005558d0.wep_set_by_file(id & 0x7fff);
    }
    mp2b0 = mp2b0 + 2;
    return 1;
}
