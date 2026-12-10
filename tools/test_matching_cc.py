import struct
import unittest

from matching_cc import aligned_body


def words(*values):
    return struct.pack(f"<{len(values)}I", *values)


JR_RA = 0x03e00008
STORE = 0xac850010


class BranchLayoutTests(unittest.TestCase):
    def test_forward_and_backward_branches_to_shifted_labels(self):
        # Forward target 3 moves to 4. The branch back to 0 also moves.
        before = words(0x14800002, 0, STORE, 0x14a0fffc, 0, JR_RA, 0)
        after = words(0x14800003, 0, STORE, 0, 0x14a0fffb, 0, JR_RA, 0)
        self.assertEqual(aligned_body(before), after)

    def test_store_fills_unconditional_delay_slot(self):
        before = words(STORE, 0x10000002, 0, 0, JR_RA, 0)
        # The target is still 8-byte aligned after scheduling.
        after = words(0x10000003, STORE, 0, 0, JR_RA, 0)
        self.assertEqual(aligned_body(before), after)

    def test_branch_can_target_store_but_cannot_skip_it(self):
        # An incoming edge to the unconditional branch must skip STORE.
        before = words(0x14800002, 0, STORE, 0x10000001, 0, JR_RA, 0)
        after = words(0x14800003, 0, STORE, 0, 0x10000001, 0, JR_RA, 0)
        self.assertEqual(aligned_body(before), after)

    def test_unsupported_control_flow_passes_through(self):
        for code in (words(0x0c000000, 0, JR_RA, 0),  # jal
                     words(0x14800000, 0, JR_RA, 0),  # target in delay slot
                     words(0x14800010, 0, JR_RA, 0)):  # external destination
            with self.subTest(code=code):
                self.assertIsNone(aligned_body(code))

    def test_explicit_return_preserves_both_results(self):
        # if (byte != 0) { *out = 7; return 7; } return 0;
        before = words(0x90820000, 0x10400003, 0x0000102d, 0x24020007,
                       0xaca20000, JR_RA, 0)
        expected = words(0x80820000, 0x10400004, 0x24020007, 0x10000004,
                         0xaca20000, 0, 0x0000102d, 0, JR_RA, 0)
        self.assertEqual(aligned_body(before, explicit=True, signed_tests=True), expected)

    def test_explicit_return_keeps_a_live_delay_slot_value(self):
        before = words(0x10400004, 0x0000102d, 0xac820000, 0x24020001,
                       0xac820004, JR_RA, 0)
        self.assertEqual(aligned_body(before, explicit=True), aligned_body(before))

    def test_index_order_swaps_only_an_add_with_the_shifted_register(self):
        shift = 0x00031880  # sll v1,v1,2
        self.assertEqual(aligned_body(words(shift, 0x00831821, JR_RA, 0), index_first=True),
                         words(shift, 0x00641821, JR_RA, 0))
        self.assertIsNone(aligned_body(words(shift, 0x00851821, JR_RA, 0), index_first=True))

    def test_late_immediate_crosses_only_one_independent_store(self):
        li = 0x24030007
        self.assertEqual(aligned_body(words(li, STORE, STORE, JR_RA, 0), late_immediates=True),
                         words(STORE, li, STORE, JR_RA, 0))
        for dependent in (0xac830010, 0xac650010):  # v1 is the value or the address
            self.assertIsNone(aligned_body(words(li, dependent, JR_RA, 0), late_immediates=True))
