class classEM_CONTROLLER;
unsigned int Emc_env_obj_attr_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return 0;
    case 1:
        return *(unsigned int *)(*(int *)(((char*)pCtrl + 0x640)) + 0x28c);
    }
    return 0;
}
