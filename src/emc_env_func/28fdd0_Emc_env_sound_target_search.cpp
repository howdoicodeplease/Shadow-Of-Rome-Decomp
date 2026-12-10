extern "C" int retail_noise_check__19classNOISE_SPOT_MANFPfiPffi(void*, float*, int, float*, float, int);
extern unsigned char g_addr_503af0[];

class classEM_CONTROLLER;

int Emc_env_sound_target_search(classEM_CONTROLLER* pCtrl, float* pos)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    default:
        break;
    case 1:
        {
            int sub = *(int *)(((char*)pCtrl + 0x640));
            if (retail_noise_check__19classNOISE_SPOT_MANFPfiPffi(
                    (void*)(g_addr_503af0), (float*)(pos), (int)(sub), (float*)(((char*)sub + 0x90)),
                    (float)(*(float *)(((char*)pCtrl + 0x650))),
                    (int)(*(unsigned char *)(((char*)sub + 0x452)))) != 0) {
                return 1;
            }
        }
        break;
    }
    return 0;
}
