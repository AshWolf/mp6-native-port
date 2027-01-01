"""What the core asks a custom board, and which board a party is on (include/mp6_board_ext.h)."""
from pathlib import Path
import subprocess
import tempfile
import unittest
from tools import apply_patches, build

ROOT=Path(__file__).resolve().parents[1]


class BoardExt(unittest.TestCase):
    def test_answers_active_board_and_records(self):
        with tempfile.TemporaryDirectory(prefix='board-ext-',dir=ROOT/'build',ignore_cleanup_errors=True) as temp:
            original=(Path(build.DECOMP)/'src/game/gamework.c').read_text(encoding='utf-8')
            patch=(ROOT/'compat/decomp/src__game__gamework.c.patch').read_text(encoding='utf-8')
            gamework=Path(temp)/'gamework.c'
            gamework.write_text(apply_patches.apply_unified_diff(original,patch,'gamework.c'),encoding='utf-8')
            exe=Path(temp)/'test.exe'
            result=subprocess.run([build.ZIG,'cc',*build.COMMON_FLAGS,'-O2','-UNDEBUG',
                'tests/native/board_ext_selftest.c',str(gamework),'src/board_ext/board_ext.c','-o',str(exe)],
                cwd=ROOT,capture_output=True,text=True,timeout=120)
            self.assertEqual(result.returncode,0,result.stderr)
            result=subprocess.run([str(exe)],capture_output=True,text=True,timeout=10)
            self.assertEqual(result.returncode,0,result.stdout+result.stderr)

    def test_which_board_runs_which_script(self):
        with tempfile.TemporaryDirectory(prefix='board-scripts-',dir=ROOT/'build',ignore_cleanup_errors=True) as temp:
            exe=Path(temp)/'test.exe'
            result=subprocess.run([build.ZIG,'cc',*build.COMMON_FLAGS,'-O2','-UNDEBUG',
                'tests/native/board_scripts_selftest.c','mp4/boards/custom/boards.c','-o',str(exe)],
                cwd=ROOT,capture_output=True,text=True,timeout=120)
            self.assertEqual(result.returncode,0,result.stderr)
            result=subprocess.run([str(exe)],capture_output=True,text=True,timeout=10)
            self.assertEqual(result.returncode,0,result.stdout+result.stderr)


if __name__=='__main__':
    unittest.main()
