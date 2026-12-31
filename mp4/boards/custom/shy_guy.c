/* MP4's Shy Guy, or the board's own look for him (its "shy_guy" line; porting/village/shy_guy.py makes one). */
#include "dolphin.h"
#include "game/board/object.h"
#include "game/hu3d.h"

#include "mp4_data.h"
#include "mp6_board_ext.h"
#include "../../../src/mp4/mod_board.h"
#include "shy_guy.h"

#define DIR_W03 119 /* MP4's w03.bin: Shy Guy's Jungle Jam */

static const int motTbl[] = { MP4_DATANUM(DIR_W03, 28), MP4_DATANUM(DIR_W03, 29), MP4_DATANUM(DIR_W03, 30),
    MP4_DATANUM(DIR_W03, 31), -1 };

MBMODELID ShyGuyCreate(BOOL linkF)
{
    const MODBOARDINFO *info = ModBoardInfoGet(mbExtActiveGet());
    BOOL ownF = info != NULL && info->shyGuyFile >= 0;
    MBMODELID id = mbObjCreate(ownF ? MOD_DATANUM(mbExtActiveGet(), info->shyGuyFile) : MP4_DATANUM(DIR_W03, 27), motTbl, linkF);

    mbObjMotionSet(id, SHY_IDLE, HU3D_MOTATTR_LOOP);
    return id;
}
