// get_area_index  0x1e6580  (96 B)  from c_area.cpp
//
// DWARF: int classAREA::get_area_index(short area)
//
// The first probe uses the array symbol directly, so MWCC emits the absolute
// `lui at; lw table[0]` form and only materialises the loop pointer after the
// compare.  The loop uses a struct pointer walk (`q++`, 8-byte stride) and one
// shared failure block:
//
//   while (1) {
//       i++;
//       q++;
//       if (i == 256 || q->id == 0xffff) { ret = -1; break; }
//       if (area == q->id) { ret = i; break; }
//   }
//
// Keeping `area` direct (no `int a` local) is what keeps it in a2; writing
// `area == q->id` rather than `q->id == area` gives retail's `bne a2,a1`.
// Verified byte-exact.

struct E {
    unsigned int id;
    unsigned int val;
};

extern E DAT_004603b0[];

extern "C" int get_area_index__9classAREAFs(void *self, short area)
{
    int ret = 0;
    if (area < 0)
        goto done;
    if (area == (int)DAT_004603b0[0].id)
        goto done;
    E *p = DAT_004603b0;
    int i = 0;
    E *q = p;
    while (1) {
        i++;
        q++;
        if (i == 256 || q->id == 0xffff) {
            ret = -1;
            break;
        }
        if (area == (int)q->id) {
            ret = i;
            break;
        }
    }
done:
    return ret;
}
