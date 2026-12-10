// Literal addresses used by the recovered sources.
//
// The retail debug data does not name these objects, so the generator
// emits the absolute address it recovered from the `lui`/`addiu` pair.
// Each entry records which recovered functions touch it; a later
// reconstruction can attach a real symbol name and type here.
#ifndef RECOVERED_SYMBOLS_H
#define RECOVERED_SYMBOLS_H

// 0x4BE2E8 - used by: ctrl36_init
#define SYM_4BE2E8 0x4BE2E8
// 0x4BE2F2 - used by: ctrl36_init
#define SYM_4BE2F2 0x4BE2F2
// 0x4EA14B - used by: exit, init
#define SYM_4EA14B 0x4EA14B
// 0x4FF574 - used by: Weapon_required_check
#define SYM_4FF574 0x4FF574
// 0x5039E1 - used by: get_search_common_status, set_search_common_status
#define SYM_5039E1 0x5039E1
// 0x5039E4 - used by: Peeping_Door_Move
#define SYM_5039E4 0x5039E4
// 0x5039E5 - used by: NPC_Gauge_off
#define SYM_5039E5 0x5039E5
// 0x5039E6 - used by: NPC_Gauge_off
#define SYM_5039E6 0x5039E6
// 0x5039E7 - used by: NPC_Gauge_off
#define SYM_5039E7 0x5039E7
// 0x552548 - used by: ctrl02_move_die
#define SYM_552548 0x552548

#endif
