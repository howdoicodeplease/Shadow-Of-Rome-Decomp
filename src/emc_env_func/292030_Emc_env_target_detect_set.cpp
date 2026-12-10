extern "C" void retail_target_set_player__18classEM_CONTROLLERFv(void*);
extern "C" void retail_target_set_near_character__18classEM_CONTROLLERFv(void*);

class classEM_CONTROLLER;

int Emc_env_target_detect_set(classEM_CONTROLLER* pCtrl, int flag)
{
    int* sub;

    switch (*(signed char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    default:
        break;
    case 1:
        sub = *(int **)(((char*)pCtrl + 0x640));
        if (flag == 0) {
            if ((*(unsigned char *)(((char*)sub + 0x452)) & 0x3f) == 1) {
                retail_target_set_player__18classEM_CONTROLLERFv((void*)(pCtrl));
            }
            else {
                retail_target_set_near_character__18classEM_CONTROLLERFv((void*)(pCtrl));
            }
        }
        else if ((flag & 1) != 0) {
            retail_target_set_player__18classEM_CONTROLLERFv((void*)(pCtrl));
        }
        break;
    }
    return 0;
}
