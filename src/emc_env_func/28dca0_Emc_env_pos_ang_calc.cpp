extern "C" short retail_Dir_get__Fffff(float, float, float, float);
extern "C" int retail_Dir_diff_get__Fii(int, int);

class classEM_CONTROLLER;

int Emc_env_pos_ang_calc(classEM_CONTROLLER* pCtrl, float* pPos)
{
    switch (*(signed char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        {
            int* sub = *(int **)(((char*)pCtrl + 0x640));
            return retail_Dir_diff_get__Fii(
                (int)(*(short *)(((char*)sub + 0x60))),
                (int)(short)retail_Dir_get__Fffff(
                    *(float *)(((char*)sub + 0x50)), *(float *)(((char*)sub + 0x58)),
                    pPos[0], pPos[2]));
        }
    case 1:
        {
            int* sub = *(int **)(((char*)pCtrl + 0x640));
            return retail_Dir_diff_get__Fii(
                (int)(*(short *)(((char*)sub + 0xb2))),
                (int)(short)retail_Dir_get__Fffff(
                    *(float *)(((char*)sub + 0x90)), *(float *)(((char*)sub + 0x98)),
                    pPos[0], pPos[2]));
        }
    }
    return 0;
}
