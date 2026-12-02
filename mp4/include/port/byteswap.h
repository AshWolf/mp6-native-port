/* Starlit MP4 layer: the part of Party Board's port/byteswap.h that MP4 minigame sources use.
 *
 * Party Board's TARGET_PC branches swap texel data that the game writes at run time (m415's stamp
 * canvas), because Aurora reads texture data in GameCube (big-endian) byte order. Starlit uses
 * Aurora too, so the swap is kept. */
#ifndef PORT_BYTESWAP_H_
#define PORT_BYTESWAP_H_

#include "dolphin.h"

static inline void byteswap_u16(u16 *value)
{
    *value = (u16)((*value >> 8) | (*value << 8));
}

static inline void byteswap_s16(s16 *value)
{
    byteswap_u16((u16 *)value);
}

static inline void byteswap_u32(u32 *value)
{
    u32 v = *value;
    *value = (v >> 24) | ((v >> 8) & 0xFF00u) | ((v << 8) & 0xFF0000u) | (v << 24);
}

static inline void byteswap_s32(s32 *value)
{
    byteswap_u32((u32 *)value);
}

#endif
