class classCHARACTER;
class classWEAPON_OBJ;

class classEM_CONTROLLER {
public:
    int weapon_point_calc(classCHARACTER *pChar);
};

int classEM_CONTROLLER::weapon_point_calc(classCHARACTER *pChar)
{
    int point = 0;
    int special = 0;
    classWEAPON_OBJ *p1 = *(classWEAPON_OBJ **)((char *)pChar + 0x51c);
    if (p1 != 0) {
        unsigned long bits = *(unsigned long *)((char *)p1 + 0x4e8);
        if ((bits & 0x01000000UL) != 0) {
            point++;
            if ((bits & 3) == 3) {
                point = 3;
                special = 1;
            }
        }
        if ((bits & 0x20000000UL) != 0) {
            point++;
        }
    }
    if (special != 0) {
        return point;
    }
    classWEAPON_OBJ *p2 = *(classWEAPON_OBJ **)((char *)pChar + 0x520);
    if (p2 != 0) {
        unsigned long bits2 = *(unsigned long *)((char *)p2 + 0x4e8);
        if ((bits2 & 0x01000000UL) != 0) {
            point++;
        }
        if ((bits2 & 0x20000000UL) != 0) {
            point++;
        }
    }
    return point;
}
