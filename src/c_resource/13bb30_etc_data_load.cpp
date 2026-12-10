struct SCENE_INFO_TBL;

extern unsigned char DAT_00551402;
extern unsigned short DAT_00507eca;

SCENE_INFO_TBL* Search_scene_info_tbl();

class classRESOURCE {
public:
    void resource_set(int, unsigned char, char*);
    void etc_data_load(unsigned int a, unsigned int b);
};

void classRESOURCE::etc_data_load(unsigned int a, unsigned int b)
{
    int sel_file_id = -1;
    SCENE_INFO_TBL* tbl = Search_scene_info_tbl();
    if (tbl != 0) {
        sel_file_id = *(short *)((char*)tbl + 0x0a);
    }
    if (sel_file_id < 0) {
        return;
    }
    resource_set(sel_file_id, 2, 0);
    if (DAT_00551402 == 2) {
        if (DAT_00507eca != 0) {
            resource_set(597, 2, 0);
        }
    }
}
