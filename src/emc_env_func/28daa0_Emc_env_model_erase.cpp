extern "C" void retail_emnpc_quit__15classEMNPC_COREFv(void*);
extern "C" void retail_emnpc_unit_quit__15classEMNPC_UNITFv(void*);

class classWORK_CORE;
int Emc_env_model_erase(classWORK_CORE* pWork)
{
    switch (*(unsigned char *)(((char*)pWork + 1))) {
    case 2:
    case 1:
        retail_emnpc_quit__15classEMNPC_COREFv((void*)(pWork));
        break;
    case 0x41:
    case 0x42:
        retail_emnpc_unit_quit__15classEMNPC_UNITFv((void*)(pWork));
        break;
    default:
        break;
    }
    return 0;
}
