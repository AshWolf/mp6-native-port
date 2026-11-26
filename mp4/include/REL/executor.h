/* Copied from the Mario Party 4 decomp (partyboard-src/include/REL/executor.h) for Starlit's MP4 layer; edits marked "Starlit". */
#ifndef REL_EXECUTOR_H
#define REL_EXECUTOR_H

#ifdef __cplusplus
extern "C" {
#endif

#include "dolphin/types.h"

extern s32 _prolog();
extern void _epilog();

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

extern void ObjectSetup(void);
extern void ModuleEpilog(void);

#ifdef __cplusplus
}
#endif

#endif /* REL_EXECUTOR_H */
