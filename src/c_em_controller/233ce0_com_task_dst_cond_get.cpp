// com_task_dst_cond_get  0x233ce0  (136 bytes)  from c_em_controller.cpp
// classEM_CONTROLLER::com_task_dst_cond_get.  Resolves the current destination
// condition for mode 2 (through the pointer at +0xb60) or mode 3 (through the
// pointer at +0xb64 and its first word), then stores the two 64-bit values into
// the optional output pointers.
//
// Both cases load the +0x20 value first and the +0x30 value second; writing
// case 2 in that order is what lets the second load fill the `b` delay slot
// exactly as retail does.  The mode byte is a signed char (`lb`), and the
// locals must start at 0 so the default path still writes zeros.

class classEM_CONTROLLER {
public:
    void com_task_dst_cond_get(unsigned long *p1, unsigned long *p2);
};

void classEM_CONTROLLER::com_task_dst_cond_get(unsigned long *p1,
                                               unsigned long *p2)
{
    unsigned long t1 = 0;
    unsigned long t0 = 0;
    switch (*(signed char *)((char *)this + 0xb73)) {
    case 2:
        {
            char *v = *(char **)((char *)this + 0xb60);
            if (v != 0) {
                t1 = *(unsigned long *)(v + 0x20);
                t0 = *(unsigned long *)(v + 0x30);
            }
        }
        break;
    case 3:
        {
            char *v = *(char **)((char *)this + 0xb64);
            if (v != 0) {
                v = *(char **)v;
                if (v != 0) {
                    t1 = *(unsigned long *)(v + 0x20);
                    t0 = *(unsigned long *)(v + 0x30);
                }
            }
        }
        break;
    }
    if (p1 != 0) {
        *p1 = t1;
    }
    if (p2 != 0) {
        *p2 = t0;
    }
}
