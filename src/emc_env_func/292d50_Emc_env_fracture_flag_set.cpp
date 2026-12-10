extern "C" void retail_fracture_bit_set__15classEMNPC_COREFii(void*, int, int);
class classEM_CONTROLLER;
void Emc_env_fracture_flag_set(classEM_CONTROLLER* pCtrl, int flag)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    case 1:
        retail_fracture_bit_set__15classEMNPC_COREFii((void*)(*(void **)(((char*)pCtrl + 0x640))), flag, 1);
        break;
    }
}
