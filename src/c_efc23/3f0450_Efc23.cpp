class classEFFECT;
class classEFC23;

class classEFC23 {
public:
    void efc2300_cut_polyline();
    void efc2301_splash();
    void efc2302_scr_splash();
    void efc2303_dead_blood();
};

void Efc23(classEFFECT* pEfc)
{
    switch (*(unsigned char *)((char*)pEfc + 3)) {
    case 0: ((classEFC23 *)pEfc)->efc2300_cut_polyline(); break;
    case 1: ((classEFC23 *)pEfc)->efc2301_splash(); break;
    case 2: ((classEFC23 *)pEfc)->efc2302_scr_splash(); break;
    case 3: ((classEFC23 *)pEfc)->efc2303_dead_blood(); break;
    }
}
