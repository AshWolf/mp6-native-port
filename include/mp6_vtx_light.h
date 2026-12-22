/* Vertex-coloured materials (HSF vtxMode 5) are drawn unlit by MP6: its boards bake light into them.
 * Models marked here have theirs lit by the scene's lights as well, so day and night show on them.
 * Custom boards: "vertex_light = 1". Marks go by HU3D model id and last until cleared. */
#ifndef MP6_VTX_LIGHT_H
#define MP6_VTX_LIGHT_H
void mp6_vtx_light_set(int model, int on);
void mp6_vtx_light_clear(void);
int mp6_vtx_light_get(int model);
#endif
