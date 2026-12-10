class classENEMY_MAN {
public:
    int scene_die_cnt_get(int);
    int scene_set_num_get(int);
    int append_rest_num_get(int);
    int scene_kill_cnt_get(int);
};
extern classENEMY_MAN DAT_004e7ce0;

class classCOLOSSEUM {
public:
    int all_die_check(int team);
    int all_kill_check(int team);
};

int classCOLOSSEUM::all_kill_check(int team)
{
    if (DAT_004e7ce0.scene_kill_cnt_get(team)
            == DAT_004e7ce0.scene_set_num_get(team)
        && DAT_004e7ce0.append_rest_num_get(team) == 0) {
        return 1;
    }
    return 0;
}
