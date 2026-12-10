// grid_adr_calc  0x289fe0  (128 bytes)  from c_world_map.cpp
// classWORLD_MAP::grid_adr_calc.  Bounds-checks the x/z position against the
// 2D layer rectangle and returns base + (z - z0) * w + (x - x0), or 0 when
// outside.
//
// The two layer coordinates must be loaded into local ints *before* the
// position loads (`int x0 = pLayer_info->x; int x = wpos[0];`).  That gives
// retail's `lh a3,0(a1); lw t0,0(a2)` order; reading pLayer_info->x only in
// the comparison swaps the two loads (four words).  The `||` form with the
// original `<`/`>=` comparisons keeps retail's `slt v0` (inverting to
// `pLayer_info->x > x` forces `slt at`), and the `dz`/`row` temporaries keep
// the multiply and final add in retail's operand order.

struct WMAP_LMAP_LAYER_INFO {
    short x;
    short y;
    short z;
    short w;
    short h;
    short pad;
    int base;
};

class classWORLD_MAP {
public:
    int grid_adr_calc(WMAP_LMAP_LAYER_INFO *pLayer_info, int *wpos);
};

int classWORLD_MAP::grid_adr_calc(WMAP_LMAP_LAYER_INFO *pLayer_info,
                                  int *wpos)
{
    int x0 = pLayer_info->x;
    int x = wpos[0];
    if (x < x0 || x >= x0 + pLayer_info->w)
        return 0;
    int z0 = pLayer_info->z;
    int z = wpos[2];
    if (z < z0 || z >= z0 + pLayer_info->h)
        return 0;
    int dz = z - z0;
    int row = dz * pLayer_info->w;
    return pLayer_info->base + row + (x - x0);
}
