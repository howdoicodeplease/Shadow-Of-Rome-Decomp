struct FILEID_TBL {
    int id;
    int fileid;
};

extern FILEID_TBL DAT_004275d0[];

int Get_stage_fileid(unsigned short stage_no)
{
    int ret = -1;
    for (int cnt = 0; DAT_004275d0[cnt].id >= 0; cnt++) {
        if (stage_no == DAT_004275d0[cnt].id) {
            ret = DAT_004275d0[cnt].fileid;
            break;
        }
    }
    return ret;
}
