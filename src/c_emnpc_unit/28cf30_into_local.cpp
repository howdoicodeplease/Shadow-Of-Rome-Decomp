// into_local  0x28cf30  (76 bytes)  from c_emnpc_unit.cpp
// classEMNPC_UNIT::into_local.  Re-initialises the unit's embedded
// classEM_CONTROLLER at this+0x90: target recalc, suspend the controller
// threads and sensors, set the byte at pCtrl+0x698, resume control, and clear
// the byte at pCtrl+0x63d.
//
// The pCtrl local (DWARF name) must be a single char pointer to this+0x90 so
// MWCC keeps it in s0 across the four calls; the byte store at +0x698 is
// scheduled into the ctrl_resume delay slot, exactly as retail.
// Verified byte-exact.

extern "C" void target_recalc(void *);
extern "C" void thread_all_suspend(void *);
extern "C" void sensor_suspend(void *);
extern "C" void ctrl_resume(void *);

class classEMNPC_UNIT {
public:
    void into_local();
};

void classEMNPC_UNIT::into_local()
{
    char *pCtrl = (char *)this + 0x90;
    target_recalc(pCtrl);
    thread_all_suspend(pCtrl);
    sensor_suspend(pCtrl);
    *(unsigned char *)(pCtrl + 0x698) = 1;
    ctrl_resume(pCtrl);
    *(unsigned char *)(pCtrl + 0x63d) = 0;
}
