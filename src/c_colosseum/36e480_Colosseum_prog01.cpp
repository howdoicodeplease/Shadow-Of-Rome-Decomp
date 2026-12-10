class classENEMY_MAN {
public:
    int scene_kill_cnt_get(int);
    int scene_set_num_get(int);
    int append_rest_num_get(int);
};
extern classENEMY_MAN DAT_004e7ce0;

class classCOLOSSEUM;

int Colosseum_prog01(classCOLOSSEUM* pColo)
{
    char* self = (char*)pColo;
    if (*(unsigned char *)(self + 1) == 0) {
        *(unsigned char *)(self + 1) = *(unsigned char *)(self + 1) + 1;
    }
    int team = *(int *)(self + 4);
    int ret;
    if (DAT_004e7ce0.scene_kill_cnt_get(team)
            == DAT_004e7ce0.scene_set_num_get(team)
        && DAT_004e7ce0.append_rest_num_get(team) == 0) {
        ret = 1;
    }
    else {
        ret = 0;
    }
    if (ret != 0) {
        return 1;
    }
    return (*(signed char *)(self + 0x1a) == -1) ? -1 : 0;
}
