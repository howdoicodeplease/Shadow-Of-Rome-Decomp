// target_work_adr_get  0x234980  (168 bytes)  from c_em_controller.cpp
// classEM_CONTROLLER::target_work_adr_get.  Maps a target mask to the matching
// work pointer: 1->+0x69c, 2->+0x6a4, 64->+0x6a8, 4->+0x6ac, 8->+0x6b0,
// 128->+0x6e0, 256->+0x6a0, 512->+0x6e4; unknown masks return 0.
//
// The cases must be listed in the order 1, 2, 64, 4, 8, 128, 256, 512.  MWCC
// dispatches in reverse source order (512 down to 1, exactly retail) while
// laying the bodies out in source order.

class classEM_CONTROLLER {
public:
    char pad0[0x69c];
    int m69c;
    int m6a0;
    int m6a4;
    int m6a8;
    int m6ac;
    int m6b0;
    char pad1[0x6e0 - 0x6b4];
    int m6e0;
    int m6e4;

    int target_work_adr_get(int id);
};

int classEM_CONTROLLER::target_work_adr_get(int id)
{
    switch (id) {
    case 1:
        return m69c;
    case 2:
        return m6a4;
    case 64:
        return m6a8;
    case 4:
        return m6ac;
    case 8:
        return m6b0;
    case 128:
        return m6e0;
    case 256:
        return m6a0;
    case 512:
        return m6e4;
    }
    return 0;
}
