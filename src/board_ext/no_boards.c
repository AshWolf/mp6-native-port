/* Only in a build without custom boards (tools/build.py --no-custom-boards): MP6's own answers to what
 * the ceremony still asks the boards' code by name. Every function here is a
 * connection yet to be moved to include/mp6_board_ext.h; with the last one gone, so is this file. */
#include "dolphin.h"

/* The ceremony (mdpresult.c): no guest */
void mp6_ceremony_open(void *parent) { (void)parent; }
int mp6_ceremony_hosted(void) { return 0; }
u32 mp6_ceremony_line(u32 mess) { return mess; }
void mp6_ceremony_bonus(int left, int right) { (void)left; (void)right; }
void mp6_ceremony_star(int goneF, int mask, int num) { (void)goneF; (void)mask; (void)num; }
void mp6_ceremony_rest(void) {}
void mp6_ceremony_winner(void) {}
void mp6_ceremony_cheer(void) {}
void mp6_ceremony_hide(void) {}
void mp6_ceremony_close(void) {}
