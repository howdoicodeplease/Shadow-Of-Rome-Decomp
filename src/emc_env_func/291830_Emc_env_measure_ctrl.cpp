class classEM_CONTROLLER;

int Emc_env_measure_ctrl(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    default:
        break;
    case 1:
        {
            float* sub = *(float **)(((char*)pCtrl + 0x640));
            if (sub == 0) {
                return 0;
            }
            *(float *)(((char*)pCtrl + 0x67c)) = *(float *)(((char*)pCtrl + 0x67c)) + *(float *)(((char*)sub + 0x73c));
        }
        break;
    }
    return 0;
}
