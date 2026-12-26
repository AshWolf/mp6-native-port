/* Pictures as the GameCube keeps them, one texel at a time, as RGB5A3 (0: clear); and the battle vote's cards for games
 * that have none (src/mp4/battle_card.c). */
#ifndef MP6_TEXTURE_H
#define MP6_TEXTURE_H

void mp6_rgb5a3_put(unsigned char *pic, int w, int x, int y, int v);
int mp6_rgb5a3_get(const unsigned char *pic, int w, int x, int y);
int mp6_cmpr_get(const unsigned char *pic, int w, int x, int y);

void mp6_battle_card_begin(int frameDataNum);
void mp6_battle_card_end(void);
void mp6_battle_card_patch(unsigned char *anim);

#endif
