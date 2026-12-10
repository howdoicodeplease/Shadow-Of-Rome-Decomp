class GEN_OBJ {
public:
    unsigned char m0;
    char pad0[4];
    unsigned char m5;
    char pad1[0x1b - 6];
    unsigned char m1b;
};

class GEN_NODE {
public:
    GEN_NODE *mp0;
    GEN_OBJ *mp4;
};

extern GEN_NODE *DAT_004e6a00;

class EM_GENERATOR_INFO {
public:
    int id;
    float pos_x;
    float pos_y;
    float pos_z;
    float rad;
    short dir;
    unsigned char door[2];
    char pad[2];
};

class classENEMY_MAN {
public:
    void generator_door_open(EM_GENERATOR_INFO *info, int door);
};

void classENEMY_MAN::generator_door_open(EM_GENERATOR_INFO *info, int door)
{
    GEN_NODE *p;
    GEN_OBJ *o;
    for (int i = 0; i < 2; i++) {
        if (info->door[i] == 255) {
            continue;
        }
        p = DAT_004e6a00;
        while (p != 0) {
            o = p->mp4;
            if ((o->m0 & 8) == 0 && info->door[i] == o->m5) {
                o->m1b = (unsigned char)door;
                break;
            }
            p = p->mp0;
        }
    }
}
