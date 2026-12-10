"""Recorded class layouts, keyed by member byte offset.

`emit_types.py --layouts` writes the member offsets it read from DWARF for every
emitted aggregate.  This module loads that table and flattens inheritance, so a
byte offset in a decompiled body can be turned back into the member name retail
actually used:

    *(unsigned int *)(((char*)self + 0x6a4))   ->   self->mSomeFlag

The rewrite matters for code generation: byte offsets encourage the compiler to
fold the offset into the base register, while member access keeps the object
base and uses the store displacement, which is what retail emits.
"""

import json
from pathlib import Path

DECOMP = Path(__file__).resolve().parent.parent
DEFAULT = DECOMP / 'build' / 'class-layouts.json'

# Sizes for the type spellings that appear in `declaration` strings.
SIZES = {
    'char': 1, 'signed char': 1, 'unsigned char': 1, 'bool': 1,
    'short': 2, 'signed short': 2, 'unsigned short': 2,
    'int': 4, 'signed int': 4, 'unsigned int': 4, 'float': 4, 'void*': 4,
    'long': 8, 'signed long': 8, 'unsigned long': 8, 'double': 8,
}


def canonical(type_name):
    name = ' '.join(type_name.replace('\t', ' ').split())
    name = name.replace(' *', '*')
    return name


def type_size(type_name):
    name = canonical(type_name)
    if name.endswith('*'):
        return 4
    return SIZES.get(name)


class Layouts:
    def __init__(self, path=DEFAULT):
        self.raw = json.loads(Path(path).read_text(encoding='utf-8'))
        self.cache = {}

    def flatten(self, class_name):
        """Return {offset: member} including inherited members, or None."""
        if class_name in self.cache:
            return self.cache[class_name]
        self.cache[class_name] = None  # cycle guard
        raw = self.raw.get(class_name)
        if raw is None:
            return None
        members = {}
        for base in raw.get('bases') or []:
            inherited = self.flatten(base['name'])
            if inherited is None:
                return None
            for offset, member in inherited.items():
                members[offset + base['offset']] = member
        for member in raw.get('members') or []:
            declaration = member.get('declaration') or ''
            spelling = declaration.rsplit(' ', 1)[0] if ' ' in declaration else declaration
            spelling = spelling.split('[')[0].strip()
            members[member['offset']] = {
                'offset': member['offset'],
                'name': member['name'],
                'size': member.get('size') or type_size(spelling),
                'declaration': declaration,
                'type': canonical(spelling),
            }
        self.cache[class_name] = members
        return members

    def member(self, class_name, offset):
        members = self.flatten(class_name) if class_name else None
        if not members:
            return None
        return members.get(offset)
