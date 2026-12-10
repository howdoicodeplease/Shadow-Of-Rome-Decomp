class classCHARACTER;
class classEM_CONTROLLER;
void Emc_env_direct_call(classEM_CONTROLLER* pCtrl, classCHARACTER* pChr, int type)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    case 1: {
        unsigned int env = *(unsigned int *)(((char*)pCtrl + 0x640));
        if (*(unsigned char *)(((char*)pChr + 1)) != 0) {
            *(char *)(((char*)pChr + 0x4d1)) = (char)type;
            *(unsigned int *)(((char*)pChr + 0x4d4)) = env;
        }
        break;
    }
    }
}
