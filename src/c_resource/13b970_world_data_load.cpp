// world_data_load  0x13b970  (132 bytes)  from c_resource.cpp
// classRESOURCE::world_data_load.  Derives a 16-bit area id from area_no,
// scans the 8-byte {id, value} table at 0x4275d0 for it (a negative id ends the
// table), and loads the matching resource with type 2 when one is found.
//
// The id must be written back into the parameter (`area_no = (area_no >> 4) &
// 0xff;`) and compared as `(unsigned short)area_no`: that keeps the id in a1
// for the whole loop, so the found value lands in t0 and is moved to a1 for the
// call.  A separate `unsigned short` local moves the id to a2, leaves the value
// in a1, and drops the `move a1,t0` (eight bytes shorter).

struct WORLD_DATA {
    int id;
    int value;
};

extern WORLD_DATA DAT_004275d0[];

class classRESOURCE {
public:
    void world_data_load(unsigned int area_no);
    void resource_set(int no, unsigned char type, char *name);
};

void classRESOURCE::world_data_load(unsigned int area_no)
{
    int val = -1;
    area_no = (area_no >> 4) & 0xff;
    int i;
    for (i = 0; DAT_004275d0[i].id >= 0; i++) {
        if ((unsigned short)area_no == DAT_004275d0[i].id) {
            val = DAT_004275d0[i].value;
            break;
        }
    }
    if (val >= 0) {
        resource_set(val, 2, 0);
    }
}
