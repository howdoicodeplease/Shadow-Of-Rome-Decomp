extern unsigned int gFogColor[];

class classSCR {
public:
    void set_scene_fog_wb();
    int mScene;
};

void classSCR::set_scene_fog_wb()
{
    *(unsigned long*)(*(int*)(*(int*)this + 0x180) + 0x10) = gFogColor[0];
    *(unsigned long*)(*(int*)(*(int*)this + 0x184) + 0x10) = gFogColor[0];
}
