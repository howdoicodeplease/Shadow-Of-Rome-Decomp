class WATER_MCB {
public:
    unsigned char type;
    char pad0[3];
    WATER_MCB *next;
};

class classWATER {
public:
    WATER_MCB *memory_release_check(WATER_MCB *p);
    char pad0[4];
    WATER_MCB *m4;
};

WATER_MCB *classWATER::memory_release_check(WATER_MCB *p)
{
    WATER_MCB *cur;
    WATER_MCB *prev;
    prev = 0;
    cur = p;
    while (cur != 0) {
        WATER_MCB *next = cur->next;
        if (cur->type == 45) {
            if (prev != 0) {
                prev->next = next;
                cur->next = m4;
                m4 = cur;
            }
            else {
                p = next;
                cur->next = m4;
                m4 = cur;
            }
        }
        else {
            prev = cur;
        }
        cur = next;
    }
    return p;
}
