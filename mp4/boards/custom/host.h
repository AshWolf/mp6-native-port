/* The closing ceremony's guest (host.c). mdpresult.c calls these by their plain declarations. */
#ifndef CUSTOM_BOARD_HOST_H
#define CUSTOM_BOARD_HOST_H

void mp6_ceremony_open(void *parent);
int mp6_ceremony_hosted(void);
void mp6_ceremony_bonus(int left, int right);
void mp6_ceremony_star(int goneF, int mask, int num);
void mp6_ceremony_rest(void);
void mp6_ceremony_winner(void);
void mp6_ceremony_cheer(void);
void mp6_ceremony_hide(void);
void mp6_ceremony_close(void);

#endif
