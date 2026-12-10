extern "C" int retail_get_area_index__9classAREAFs(void*, short);
extern unsigned char g_addr_4ea0d0[];

class classSAVEDATA {
public:
    void set_scene_no(unsigned short scene, unsigned short no);
};

void classSAVEDATA::set_scene_no(unsigned short scene, unsigned short no)
{
    int idx;

    idx = retail_get_area_index__9classAREAFs((void*)(g_addr_4ea0d0), (short)(scene));
    ((unsigned short *)(((char*)this + 0xf32)))[idx] = no;
    return;
}
