extern int DAT_004e6e80[];
class classHIT;
class classHIT_MAN {
public:
    int hit_remove(classHIT* pHit);
};

int classHIT_MAN::hit_remove(classHIT* pHit)
{
    int n = 0;
    int* p = DAT_004e6e80;
    for (int i = 0; i < *(signed char*)this; i++) {
        if ((void*)p[0] == pHit) {
            p[0] = 0;
            n = n + 1;
        }
        p = p + 2;
    }
    return n;
}
