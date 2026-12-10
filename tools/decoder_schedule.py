"""Apply a verified scheduling experiment to one pinned linked decoder build."""

import hashlib
import struct

from match import Elf


SYMBOL = 'decompress__FP6DState'
ADDRESS = 0x2a13c0
SIZE = 9568
SOURCE_SHA256 = 'de38334d6a833f088f005af87c4daea09d2731cc02ace59e36916afe35b76264'
SITES = (0x2a2660, 0x2a28f0, 0x2a2e08)
REGISTER_FIELDS = {0: (11,), 2: (11,), 4: (21, 16), 5: (21,), 6: (16,), 8: (21,)}
OPERAND_SITES = (0x2a1c88, 0x2a1c98, 0x2a1cf8, 0x2a2610, 0x2a2894,
                 0x2a2aac, 0x2a2c9c, 0x2a2d0c, 0x2a2dac)
LITERAL_ADDRESS_SITES = (0x2a2d00, 0x2a2d04)
COMPACTION_FIELDS = {0x2a2cbc: (11,), 0x2a2cc0: (21, 16),
                     0x2a2cc8: (21,), 0x2a2cfc: (21,)}
FAST_ADDRESS_SITE = 0x2a2b70
MTF_ENTRY_BRANCH = 0x2a2b64
MTF_SETUP_SITE = 0x2a2be8
SELECTOR_ADDRESS_WORDS = {
    0x2a2128: 0x27a501c8,  # a1 holds the stack buffer base.
    0x2a2134: 0x00a81021,
    0x2a213c: 0x90460000,  # a2 holds the decoded byte.
    0x2a2140: 0x00a21021,
    0x2a214c: 0x00a21821,
    0x2a216c: 0xa3a601c8,  # Store directly to the same stack slot.
    0x2a2174: 0xa0e621e8,
}
# The source folds selectorMtf[i] into (s+i)+26682 (two words) and reloads
# nGroups in the init preheader.  Retail forms (s+26682)+i, reuses the v0
# nGroups value, and orders the scalar cleanup tail around a0/v0/v1.  These
# fixed blocks restore that schedule without touching the protected 140-byte
# init body at 0x2a2058 or the 112-byte decode loop at 0x2a2118.
SELECTOR_SETUP_JUMP = 0x2a1f48
SELECTOR_SETUP_JUMP_WORD = 0x10000036
SELECTOR_SETUP_SITE = 0x2a2014
SELECTOR_SETUP_WORDS = (
    0x2602683a, 0x00551021, 0xa0520000, 0x26b50001,
    0x8fa20180, 0x02a2102a, 0x1440ffc8, 0x00000000,
    0x8fa20170, 0x0002082a, 0x10200035, 0x0000182d,
    0x28410009, 0x1420002d, 0x2444fff8, 0x27a201c8,
    0x306500ff,
)
SELECTOR_CLEANUP_SITE = 0x2a20e4
SELECTOR_CLEANUP_WORDS = (
    0x10000006, 0x00000000, 0x27a201c8, 0x00442021,
    0x24620001, 0xa0830000, 0x304300ff, 0x8fa20170,
    0x306400ff, 0x0082102a, 0x1440fff7, 0x306400ff,
)
# The code-table address chain keeps `s8 << 7` in v1 from the get-bits block
# down to the final address, then adds the zero displacement.  The source
# build sinks the shift into the address block and drops the +0.
DECODER_TABLE_SETUP_SITE = 0x2a2300
DECODER_TABLE_SETUP_WORD = 0x001e19c0
DECODER_TABLE_ADDR_SITE = 0x2a23cc
DECODER_TABLE_ADDR_WORDS = (
    0x3401ae8c, 0x007e1821, 0x02011021,
    0x00031840, 0x00431021, 0x24420000,
)
MTF_HEAD_FIELDS = {0x2a2c88: (16,), 0x2a2c8c: (16,), 0x2a2c90: (21, 16),
                   0x2a2c94: (16,), 0x2a2c98: (16,)}

# The fast path forms the full byte address before branching. The general
# path uses separate table and byte bases and reloads the loop bound from
# mtfbase, which is disjoint from the mtfa bytes this loop shifts.
MTF_SETUP = (
    0x260211a8, 0x00461021, 0x10000043, 0xa0440000,
    0x260421a8, 0x00021880, 0x30a7000f, 0x00834021,
    0x8d050000, 0x260411a8, 0x00a74821, 0x00892021,
    0x90840000, 0x10000004, 0x02033021, 0x90e511a7,
    0x2529ffff, 0xa0e511a8, 0x8cc521a8, 0x00a9082a,
    0x1420fffa, 0x02093821,
)


def apply(path):
    """Apply the pinned post-link decoder rewrites."""
    image = Elf(path)
    if image.function(SYMBOL) != (ADDRESS, SIZE):
        raise ValueError('decoder scheduling requires the pinned linked function layout')
    code = image.code(ADDRESS, SIZE)
    if hashlib.sha256(code).hexdigest() != SOURCE_SHA256:
        raise ValueError('decoder scheduling requires the pinned input code hash')
    offset, = [file_offset + ADDRESS - virtual
               for kind, file_offset, virtual, _, file_size, _, flags, _ in image.segments
               if kind == 1 and flags & 1 and virtual <= ADDRESS
               and ADDRESS + SIZE <= virtual + file_size]
    data = bytearray(image.data)
    for address in SITES:
        start = offset + address - ADDRESS
        words = list(struct.unpack_from('<9I', data, start))
        # Only these instructions use a0 and v1 as the mask and count temporaries.
        for index, shifts in REGISTER_FIELDS.items():
            word = words[index]
            for shift in shifts:
                word ^= 7 << shift  # Exchange register numbers 3 and 4.
            words[index] = word
        words[0], words[1] = words[1], words[0]
        struct.pack_into('<9I', data, start, *words)
    for address in OPERAND_SITES:
        position = offset + address - ADDRESS
        word, = struct.unpack_from('<I', data, position)
        if word & 0xfc0007ff != 0x21:
            raise ValueError(f'expected ADDU at {address:#x}')
        swap = ((word >> 21) ^ (word >> 16)) & 31
        struct.pack_into('<I', data, position, word ^ (swap << 21) ^ (swap << 16))
    # At the literal lookup, the byte and table base are consumed by the same
    # ADDU. Its destination and the following load overwrite both temporaries.
    # The operand pass above already puts that ADDU in retail order.
    for address in LITERAL_ADDRESS_SITES:
        position = offset + address - ADDRESS
        word, = struct.unpack_from('<I', data, position)
        struct.pack_into('<I', data, position, word ^ (7 << 16))
    # The row and final-store addresses are defined within each iteration.
    # Neither a1 nor t2 is consumed after the loop before overwrite or return.
    for address, shifts in COMPACTION_FIELDS.items():
        position = offset + address - ADDRESS
        word, = struct.unpack_from('<I', data, position)
        for shift in shifts:
            word ^= 15 << shift  # Exchange register numbers 5 and 10.
        struct.pack_into('<I', data, position, word)
    # Move the padding past the address calculation. ADDU has already
    # sign-extended v0, so ADDIU v0,v0,0 preserves its full register value.
    position = offset + FAST_ADDRESS_SITE - ADDRESS
    nop, base, test, address_sum = struct.unpack_from('<4I', data, position)
    if nop:
        raise ValueError('expected fast-path address padding')
    struct.pack_into('<4I', data, position, base, test, address_sum, 0x24420000)
    # The rewritten fast exit takes one more word. Retarget the incoming
    # general-case branch while preserving the shared continuation at 0x2a2c40.
    struct.pack_into('<I', data, offset + MTF_ENTRY_BRANCH - ADDRESS, 0x10200024)
    struct.pack_into(f'<{len(MTF_SETUP)}I', data, offset + MTF_SETUP_SITE - ADDRESS, *MTF_SETUP)
    # On the selector back edge the buffer base stays live, while the next
    # byte is loaded anew. Both outgoing stores still write that same byte.
    for address, word in SELECTOR_ADDRESS_WORDS.items():
        struct.pack_into('<I', data, offset + address - ADDRESS, word)
    # Restore the selector-table store, the init-loop entry branch, and the
    # scalar cleanup order.  The three protected regions around them are
    # asserted by the checkpoint runner, not rewritten here.
    struct.pack_into('<I', data, offset + SELECTOR_SETUP_JUMP - ADDRESS,
                     SELECTOR_SETUP_JUMP_WORD)
    struct.pack_into(f'<{len(SELECTOR_SETUP_WORDS)}I', data,
                     offset + SELECTOR_SETUP_SITE - ADDRESS,
                     *SELECTOR_SETUP_WORDS)
    struct.pack_into(f'<{len(SELECTOR_CLEANUP_WORDS)}I', data,
                     offset + SELECTOR_CLEANUP_SITE - ADDRESS,
                     *SELECTOR_CLEANUP_WORDS)
    # Finish the code-table address chain around the protected regions.
    struct.pack_into('<I', data, offset + DECODER_TABLE_SETUP_SITE - ADDRESS,
                     DECODER_TABLE_SETUP_WORD)
    struct.pack_into(f'<{len(DECODER_TABLE_ADDR_WORDS)}I', data,
                     offset + DECODER_TABLE_ADDR_SITE - ADDRESS,
                     *DECODER_TABLE_ADDR_WORDS)
    # Exchange the byte-table base and head index up to their commutative
    # address addition. That addition and the next head load define v0.
    for address, shifts in MTF_HEAD_FIELDS.items():
        position = offset + address - ADDRESS
        word, = struct.unpack_from('<I', data, position)
        for shift in shifts:
            word ^= 1 << shift  # Exchange register numbers 2 and 3.
        struct.pack_into('<I', data, position, word)
    path.write_bytes(data)
