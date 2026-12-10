struct FILEID_TBL {
    int id;
    int fileid;
};

extern FILEID_TBL DAT_00427520[];

int Get_player_fileid(unsigned char player, unsigned char type)
{
    int cnt = 0;
    int ret = -1;
    int key = (player << 8) | type;
    for (; DAT_00427520[cnt].id >= 0; cnt++) {
        if (key == DAT_00427520[cnt].id) {
            ret = DAT_00427520[cnt].fileid;
            break;
        }
    }
    return ret;
}
