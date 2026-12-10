class classEM_CONTROLLER;

float Emc_env_obj_rad_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(signed char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return 0.0f;
    case 1:
        {
            int* sub = *(int **)(((char*)pCtrl + 0x640));
            if (*(signed char *)(((char*)sub + 0x280)) != 0) {
                int* w = *(int **)(((char*)sub + 0x284));
                if (w != 0) {
                    return *(float *)(((char*)w + 0x10));
                }
            }
        }
        break;
    default:
        break;
    }
    return 0.0f;
}
