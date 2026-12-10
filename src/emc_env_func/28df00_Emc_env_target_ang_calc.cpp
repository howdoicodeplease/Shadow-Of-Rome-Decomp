extern "C" short retail_Dir_get__Fffff(float, float, float, float);
extern "C" int retail_Dir_diff_get__Fii(int, int);

class classEM_CONTROLLER;
class classWORK_CORE;

int Emc_env_target_ang_calc(classEM_CONTROLLER* pCtrl, classWORK_CORE* pWork)
{
    switch (*(signed char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    default:
        break;
    case 1:
        {
            int* sub = *(int **)(((char*)pCtrl + 0x640));
            if (pWork != 0) {
                return retail_Dir_diff_get__Fii(
                    (int)(*(short *)(((char*)sub + 0xb2))),
                    (int)((short)retail_Dir_get__Fffff(
                        *(float *)(((char*)sub + 0x90)), *(float *)(((char*)sub + 0x98)),
                        *(float *)(((char*)pWork + 0x90)), *(float *)(((char*)pWork + 0x98)))));
            }
        }
        break;
    }
    return 0;
}
