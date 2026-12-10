extern unsigned int gFogColor[];

class classSCR {
public:
    void set_scene_fog_c();
    int mScene;
};

void classSCR::set_scene_fog_c()
{
    unsigned int* scene = *(unsigned int**)this;
    unsigned int idx = *(unsigned char*)0x4ea14a;
    *(unsigned long*)(scene[idx + 0x60] + 0x10) = gFogColor[0];
}
