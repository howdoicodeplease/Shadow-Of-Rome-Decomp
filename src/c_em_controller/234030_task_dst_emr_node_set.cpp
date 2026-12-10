// Recovered from c_em_controller.cpp:
// Clean C (no inline asm outside vu0.h).

#include "include/vu0.h"
typedef struct EMPLOT_EMR_NODE_WORK EMPLOT_EMR_NODE_WORK;
class classEM_CONTROLLER {
public:
    void task_dst_emr_node_set(EMPLOT_EMR_NODE_WORK* pNode);
};
void classEM_CONTROLLER::task_dst_emr_node_set(EMPLOT_EMR_NODE_WORK* pNode)
{
    char *self = (char *)this;
    if (pNode != 0) {
        Vu0CopyVector((float *)(self + 0xb60), (float *)((char *)pNode + 32));
        *(float *)(self + 0xb80) = *(float *)((char *)pNode + 0xc);
    } else {
        *(unsigned int *)(self + 0xb80) = 0x41200000;
    }
    *(unsigned char *)(self + 0xb73) = 1;
    *(void **)(self + 0xb90) = pNode;
}
