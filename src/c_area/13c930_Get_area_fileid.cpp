struct AREA_FILEID_TBL {
    int id;
    int value;
};

extern AREA_FILEID_TBL DAT_004603b0[];

int Get_area_fileid(unsigned short area_no)
{
    int ret = -1;
    for (int cnt = 0; DAT_004603b0[cnt].id >= 0; cnt++) {
        if (area_no == DAT_004603b0[cnt].id) {
            ret = DAT_004603b0[cnt].value;
            break;
        }
    }
    return ret;
}
