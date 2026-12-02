#ifndef GUARD_CARD_BATTLE_H
#define GUARD_CARD_BATTLE_H

#include "global.h"

#define CARD_BATTLE_TEAM_SIZE 3
#define CARD_BATTLE_MOVES_PER_MON 4
#define CARD_BATTLE_COPIES_PER_MOVE 3
#define CARD_BATTLE_MAX_DECK_SIZE (CARD_BATTLE_TEAM_SIZE * CARD_BATTLE_MOVES_PER_MON * CARD_BATTLE_COPIES_PER_MOVE)
#define CARD_BATTLE_HAND_SIZE 5
#define CARD_BATTLE_MAX_RANK 3
#define CARD_BATTLE_STARTING_AP 3
#define CARD_BATTLE_MAX_ENERGY 100
#define CARD_BATTLE_ENERGY_PER_RANK 20

enum CardBattleCategory
{
    CARD_BATTLE_CATEGORY_ATTACK,
    CARD_BATTLE_CATEGORY_SUPPORT,
    CARD_BATTLE_CATEGORY_UTILITY,
};

struct CardBattleMoveSet
{
    u16 moves[CARD_BATTLE_MOVES_PER_MON];
    u8 categories[CARD_BATTLE_MOVES_PER_MON];
};

struct CardBattleCard
{
    u16 move;
    u8 pokemonSlot;
    u8 category;
    u8 rank;
};

struct CardBattleState
{
    struct CardBattleCard drawPile[CARD_BATTLE_MAX_DECK_SIZE];
    struct CardBattleCard discardPile[CARD_BATTLE_MAX_DECK_SIZE];
    struct CardBattleCard hand[CARD_BATTLE_HAND_SIZE];
    u8 drawCount;
    u8 discardCount;
    u8 handCount;
    u8 actionPoints;
    u8 activeCardRank;
    bool8 lastActionWasCard;
    bool8 repeatMoveSelection;
    bool8 awaitingAdditionalMove;
    u8 energy[CARD_BATTLE_TEAM_SIZE];
    u8 deckSize;
    bool8 initialized;
};

extern struct CardBattleState gCardBattleState;

void CardBattle_Init(struct CardBattleState *state, const struct CardBattleMoveSet moveSets[CARD_BATTLE_TEAM_SIZE]);
void CardBattle_DrawToHand(struct CardBattleState *state);
bool8 CardBattle_MergeAdjacent(struct CardBattleState *state, u8 leftIndex);
bool8 CardBattle_PlayCard(struct CardBattleState *state, u8 handIndex, struct CardBattleCard *playedCard);
bool8 CardBattle_UseUltimate(struct CardBattleState *state, u8 pokemonSlot);
void CardBattle_BeginTurn(struct CardBattleState *state);
void CardBattle_EndRound(struct CardBattleState *state);

#endif // GUARD_CARD_BATTLE_H
