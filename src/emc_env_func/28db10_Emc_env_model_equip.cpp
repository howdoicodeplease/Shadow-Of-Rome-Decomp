class classEM_CONTROLLER;
class classEMNPC_CORE;
class classCHARACTER;
class classWORK_CORE;

extern "C" void* retail_om_equip(classEM_CONTROLLER* pCtrl, classEMNPC_CORE* pEm,
                                 int om_id, int type, int kind, int parts);
extern "C" void* retail_weapon_equip(classCHARACTER* pChar, int wep_id,
                                     int type, int kind, int parts,
                                     void* pMat, int flag);
extern "C" void* retail_manage_model_entry(classEM_CONTROLLER* pCtrl, int no,
                                           classWORK_CORE* pWork);

int Emc_env_model_equip(classEM_CONTROLLER* pCtrl, int no, int grp, int id,
                        int type, int kind, int parts)
{
    switch (*(signed char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    case 1:
        {
            classEMNPC_CORE* sub = *(classEMNPC_CORE **)(((char*)pCtrl + 0x640));
            void* p = 0;
            switch (grp) {
            case 4:
                p = retail_weapon_equip((classCHARACTER*)sub, id, type, kind,
                                        parts, 0, -1);
                break;
            case 8:
                p = retail_om_equip(pCtrl, sub, id, type, kind, parts);
                break;
            }
            if (p != 0) {
                retail_manage_model_entry(pCtrl, no, (classWORK_CORE*)p);
            }
        }
        break;
    }
    return 0;
}
