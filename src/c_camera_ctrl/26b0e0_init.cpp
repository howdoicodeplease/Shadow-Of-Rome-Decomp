extern "C" int ext_00125d58(int, int, int);
extern "C" void retail_init__11classCAMERAFv(void*);
extern "C" void retail_reset__16classCAMERA_CTRLFv(void*);

class classCAMERA;
struct CAM_CTRL {
    char pad[8];
    classCAMERA* camera;
};

class classCAMERA_CTRL {
public:
    void init(classCAMERA* pCamera);
};

void classCAMERA_CTRL::init(classCAMERA* pCamera)
{
    CAM_CTRL* hdr = (CAM_CTRL*)this;

    hdr->camera = pCamera;
    ext_00125d58((int)(pCamera), (int)(0), (int)(0x70));
    retail_init__11classCAMERAFv((void*)(pCamera));
    retail_reset__16classCAMERA_CTRLFv((void*)(this));
    return;
}
