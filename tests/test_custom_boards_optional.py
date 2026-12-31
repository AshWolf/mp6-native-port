"""The game's own code names no custom board, and builds without them (porting/board_interface.md)."""
from pathlib import Path
import re
import unittest
from tools import build, native_mp4

ROOT=Path(__file__).resolve().parents[1]
BOARDS={*native_mp4.CUSTOM_BOARD_SOURCES,*build.CUSTOM_BOARD_SOURCES}
BOARD_FILES=BOARDS|{'src/mp4/mod_board.h','src/mp4/god_face.h',*build.NO_CUSTOM_BOARD_SOURCES}

# The boards' code by name, a board by name, or a board by its number.
NAMES=re.compile(r'ModBoard\w*|MODBOARD\w*|mod_board\b|modw30\w*|mp6_ceremony_\w+|mp6_menu_board_\w+|mp6_board_logo_\w+|'
                 r'mp6_result_picture\w*|mp6_result_board_name|GodEyes\w*|mp6_board_(?:banner|sign)_paint|boards/custom|'
                 r'(?i:aurora lane|chrismouth|backrooms)|\bw3\d\b')

# What the port itself provides for them: an overlay number, and files data/w30.bin to w39.bin.
SLOT={'compat/decomp/include__ovl_table.h.patch','compat/decomp/src__game__charman.c.patch','src/mods/quick_play.c',
      'src/os/dll_bridge.c','compat/decomp/src__game__data.c.patch','include/mp4_data.h'}

# Still to be moved to include/mp6_board_ext.h. Take a file out once it is done.
PARTY='compat/decomp/src__REL__mdpartydll__mdparty.c.patch'
CEREMONY='compat/decomp/src__REL__mdpresultdll__mdpresult.c.patch'
LEFT={
    PARTY: {'ModBoardFeaturedGet','ModBoardPendingSet','ModBoardPendingGet','ModBoardPickerMes','ModBoardDataDirGet',
            'ModBoardBaseGet','mp6_menu_board_dress','mp6_menu_board_card','mod_board','modw30dll','w30','w39'},
    CEREMONY: {'mp6_ceremony_'+n for n in ('open','hosted','line','bonus','star','rest','winner','cheer','hide','close')}
              |{'mp6_result_board_name','mod_board','boards/custom'},
    'compat/decomp/src__board__opening.c.patch': {'mp6_board_logo_has'},
    'src/audio/costume_voice.c': {'mp6_board_logo_patch'},
    'compat/decomp/src__REL__resultDll__player_results.c.patch': {'mp6_result_picture_show','mp6_result_picture_kill'},
    'compat/decomp/src__REL__resultDll__team_results.c.patch': {'mp6_result_picture_show','mp6_result_picture_kill'},
}


def named():
    found={}
    for folder in ('compat/decomp','src','include','mp4','mp7'):
        for path in sorted((ROOT/folder).rglob('*')):
            rel=path.relative_to(ROOT).as_posix()
            if not path.is_file() or rel in BOARD_FILES or rel in SLOT or rel.startswith('mp4/boards/custom/'): continue
            text=path.read_text(encoding='utf-8',errors='replace')
            if path.suffix=='.patch': # what the patch adds to the decomp, not its own header lines
                text='\n'.join(l[1:] for l in text.splitlines() if l.startswith('+') and not l.startswith('+++'))
            names=set(NAMES.findall(text))
            if names: found[rel]=names
    return found


class CustomBoardsOptional(unittest.TestCase):
    maxDiff=None

    def test_the_core_names_no_board(self):
        self.assertEqual(named(),LEFT,'the core asks a board through include/mp6_board_ext.h, without naming it')

    def test_left_out_of_the_build(self):
        def sources(**kw):
            return {Path(p).relative_to(ROOT).as_posix() for p,*_ in build.collect_units(False,**kw) if Path(p).is_relative_to(ROOT)}
        full,without=sources(),sources(custom_boards=False)
        runtime={f'mp4/boards/custom/{n}' for n in native_mp4.BOARDS['custom']}
        self.assertEqual(full-without,BOARDS|runtime)
        self.assertEqual(without-full,build.NO_CUSTOM_BOARD_SOURCES)


if __name__=='__main__':
    unittest.main()
