/* MP6 native port -- Party Mode's costume select screen (src/gx/ui/costume_select.cpp).
 *
 * Stands in for the stock character cards. Every entry is either a stock character or a model from
 * the character library (porting/mkchar.py) that borrows one character's ("base") moves and voice.
 * A base can be taken by one player only. For an eight-player party (include/mp6_eight_player.h) each
 * player picks a pair with the one controller: the lead, then the partner. mdparty calls open(), then step() once a frame until it
 * returns non-zero; the screen turns the matching models on itself before reporting DONE.
 *
 * Plain C so the game code can call it; all pad input is passed in. */
#ifndef MP6_COSTUME_SELECT_H
#define MP6_COSTUME_SELECT_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Mp6CostumePlayer {
    int isCom;
    int padNo;
    int character;  /* out: CHARNO_* of the base. in: the previous pick, or -1 */
    int partner;    /* the same for a pair's second character; -1 in a four-player party */
    int difficulty; /* in/out, CPU players only */
} Mp6CostumePlayer;

enum { MP6_COSTUME_RUNNING = 0, MP6_COSTUME_DONE = 1, MP6_COSTUME_BACK = 2, MP6_COSTUME_QUIT = -1 };
enum { MP6_COSTUME_SE_NONE, MP6_COSTUME_SE_MOVE, MP6_COSTUME_SE_PICK, MP6_COSTUME_SE_BACK, MP6_COSTUME_SE_NO };

enum { MP6_COSTUME_PROMPT_HUMAN, MP6_COSTUME_PROMPT_CPU, MP6_COSTUME_PROMPT_DIFFICULTY, MP6_COSTUME_PROMPT_NONE };
/* Which of the retail prompts fits now, and how many CPUs still have to choose.
 * NONE once everyone has: leave the last one up. */
int mp6CostumeSelectPrompt(int *cpusLeft);

/* 1 when the screen should replace the cards: the UI is up, the library has a model, and
 * MP6_COSTUME_SELECT is not "0". */
int mp6CostumeSelectAvailable(void);
/* 1 when the screen can pick pairs: that needs no model in the library, only the UI and its art. */
int mp6CostumeSelectPairsAvailable(void);
/* toadetteLocked and maxDifficulty (2 or 3) follow the save's unlocks. */
void mp6CostumeSelectOpen(const Mp6CostumePlayer players[4], int pairs, int toadetteLocked, int maxDifficulty);
/* btnDown/dirRep: HuPadBtnDown and HuPadDStkRep for the four pads. *sound is an MP6_COSTUME_SE_*;
 * *voice is the CHARNO_* that was just picked, or -1. */
int mp6CostumeSelectStep(const unsigned short btnDown[4], const unsigned char dirRep[4], Mp6CostumePlayer players[4],
                         int *sound, int *voice);

#ifdef __cplusplus
}
#endif

#endif
