// Recovered from c_hit.cpp: classHIT::work_set_common at 0x173340, 212 bytes.
//
// The hit pool is an array of 0xc0-byte HIT_WORK records at self+4, indexed by
// `id` and bounded by self+0 (the record count).  Two locals are load-bearing:
// `base` holds the pool pointer only until the record is computed, so it lives
// in t4; `p` survives the world_pos_calc call, so it lives in s0.  Folding them
// into one variable keeps the whole pointer in s0 and costs two words
// (lw s0 / bnez s0 instead of lw t4 / bnez t4).
//
// The `(base = *(unsigned char**)(self + 4)) == 0` assignment inside the
// short-circuit condition is also deliberate: it emits retail's `beqz num;
// nop; lw t4; bnez t4` order.  Loading `base` before the condition hoists the
// load and changes the whole branch layout.

extern "C" void retail_world_pos_calc__8classHITFP8HIT_WORK(void*, void*);
typedef struct HIT_WORK HIT_WORK;

class classHIT {
public:
    HIT_WORK* work_set_common(int id, int type, int group, int hit_id, float (*pMat)[4][4], float (*pPos0)[4], float (*pPos1)[4], float rad0, float rad1, int hit_num, float time_div);
};

HIT_WORK* classHIT::work_set_common(int id, int type, int group, int hit_id, float (*pMat)[4][4], float (*pPos0)[4], float (*pPos1)[4], float rad0, float rad1, int hit_num, float time_div)
{
    unsigned char* self = (unsigned char*)this;
    int num = *(int*)self;
    if (id >= num) return (HIT_WORK*)0;
    unsigned char* base;
    if (num == 0 || (base = *(unsigned char**)(self + 4)) == 0) return (HIT_WORK*)0;
    unsigned char* p = base + id * 0xc0;
    *p = 1;
    p[1] = (unsigned char)type;
    p[2] = (unsigned char)group;
    *(int*)(p + 0x60) = hit_id;
    p[3] = 0;
    *(void**)(p + 8) = pMat;
    *(void**)(p + 0xc) = pPos0;
    *(void**)(p + 0x10) = pPos1;
    retail_world_pos_calc__8classHITFP8HIT_WORK((void*)self, (void*)p);
    *(float*)(p + 0x14) = rad0;
    *(float*)(p + 0x18) = rad1;
    p[0x1c] = (unsigned char)hit_num;
    p[0x1d] = (unsigned char)(int)time_div;
    return (HIT_WORK*)p;
}
