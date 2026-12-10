class classEMNPC_CORE;

struct ENEMY_TAIL {
    char pad[0x394];
    void* camera;
};

class classENEMY_MAN {
public:
    void view_camera_set(classEMNPC_CORE* pEm, int overwrite);
};

void classENEMY_MAN::view_camera_set(classEMNPC_CORE* pEm, int overwrite)
{
    ENEMY_TAIL* hdr = (ENEMY_TAIL*)this;

    if (((hdr->camera == (void *)0x0) || (hdr->camera == pEm)) || (overwrite != 0)) {
        hdr->camera = pEm;
    }
    return;
}
