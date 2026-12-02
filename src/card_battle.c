#include "global.h"
#include "card_battle.h"
#include "random.h"
#include "constants/moves.h"

static void ShuffleCards(struct CardBattleCard *cards, u8 count)
{
    u8 i;

    for (i = count; i > 1; i--)
    {
        u8 j = Random() % i;
        struct CardBattleCard temp = cards[i - 1];

        cards[i - 1] = cards[j];
        cards[j] = temp;
    }
}

static void DiscardCard(struct CardBattleState *state, const struct CardBattleCard *card)
{
    if (state->discardCount < CARD_BATTLE_MAX_DECK_SIZE)
        state->discardPile[state->discardCount++] = *card;
}

static bool8 RefillDrawPile(struct CardBattleState *state)
{
    u8 i;

    if (state->discardCount == 0)
        return FALSE;

    state->drawCount = state->discardCount;
    for (i = 0; i < state->discardCount; i++)
        state->drawPile[i] = state->discardPile[i];

    state->discardCount = 0;
    ShuffleCards(state->drawPile, state->drawCount);
    return TRUE;
}

void CardBattle_Init(struct CardBattleState *state, const struct CardBattleMoveSet moveSets[CARD_BATTLE_TEAM_SIZE])
{
    u8 pokemon;
    u8 moveSlot;
    u8 copy;

    state->drawCount = 0;
    state->discardCount = 0;
    state->handCount = 0;
    state->actionPoints = CARD_BATTLE_STARTING_AP;
    state->activeCardRank = 0;
    state->lastActionWasCard = FALSE;
    state->repeatMoveSelection = FALSE;
    state->awaitingAdditionalMove = FALSE;
    state->deckSize = 0;
    state->initialized = TRUE;

    for (pokemon = 0; pokemon < CARD_BATTLE_TEAM_SIZE; pokemon++)
    {
        state->energy[pokemon] = 0;
        for (moveSlot = 0; moveSlot < CARD_BATTLE_MOVES_PER_MON; moveSlot++)
        {
            u16 move = moveSets[pokemon].moves[moveSlot];

            if (move == MOVE_NONE)
                continue;

            for (copy = 0; copy < CARD_BATTLE_COPIES_PER_MOVE; copy++)
            {
                struct CardBattleCard *card;

                if (state->deckSize >= CARD_BATTLE_MAX_DECK_SIZE)
                    break;

                card = &state->drawPile[state->deckSize++];
                card->move = move;
                card->pokemonSlot = pokemon;
                card->category = moveSets[pokemon].categories[moveSlot];
                card->rank = 1;
            }
        }
    }

    state->drawCount = state->deckSize;
    ShuffleCards(state->drawPile, state->drawCount);
    CardBattle_DrawToHand(state);
}

void CardBattle_DrawToHand(struct CardBattleState *state)
{
    while (state->initialized && state->handCount < CARD_BATTLE_HAND_SIZE)
    {
        if (state->drawCount == 0 && !RefillDrawPile(state))
            break;

        state->hand[state->handCount++] = state->drawPile[--state->drawCount];
    }
}

bool8 CardBattle_MergeAdjacent(struct CardBattleState *state, u8 leftIndex)
{
    struct CardBattleCard *left;
    struct CardBattleCard *right;
    u8 i;

    if (!state->initialized || leftIndex + 1 >= state->handCount)
        return FALSE;

    left = &state->hand[leftIndex];
    right = &state->hand[leftIndex + 1];

    if (left->move != right->move
     || left->pokemonSlot != right->pokemonSlot
     || left->category != right->category
     || left->rank != right->rank
     || left->rank >= CARD_BATTLE_MAX_RANK)
        return FALSE;

    left->rank++;
    for (i = leftIndex + 1; i + 1 < state->handCount; i++)
        state->hand[i] = state->hand[i + 1];

    state->handCount--;
    return TRUE;
}

bool8 CardBattle_PlayCard(struct CardBattleState *state, u8 handIndex, struct CardBattleCard *playedCard)
{
    u8 i;
    struct CardBattleCard card;

    if (!state->initialized || state->actionPoints == 0 || handIndex >= state->handCount)
        return FALSE;

    card = state->hand[handIndex];
    if (card.pokemonSlot >= CARD_BATTLE_TEAM_SIZE)
        return FALSE;

    *playedCard = card;
    state->activeCardRank = card.rank;
    state->lastActionWasCard = TRUE;
    state->energy[card.pokemonSlot] += card.rank * CARD_BATTLE_ENERGY_PER_RANK;
    if (state->energy[card.pokemonSlot] > CARD_BATTLE_MAX_ENERGY)
        state->energy[card.pokemonSlot] = CARD_BATTLE_MAX_ENERGY;

    state->actionPoints--;
    DiscardCard(state, &card);

    for (i = handIndex; i + 1 < state->handCount; i++)
        state->hand[i] = state->hand[i + 1];

    state->handCount--;
    return TRUE;
}

bool8 CardBattle_UseUltimate(struct CardBattleState *state, u8 pokemonSlot)
{
    if (!state->initialized
     || state->actionPoints == 0
     || pokemonSlot >= CARD_BATTLE_TEAM_SIZE)
        return FALSE;

    if (state->energy[pokemonSlot] < CARD_BATTLE_MAX_ENERGY)
        return FALSE;

    // An Ultimate is still a card action and must consume one AP. Without
    // this cost, the turn scheduler can grant extra actions after an Ultimate.
    state->actionPoints--;
    state->energy[pokemonSlot] = 0;
    state->activeCardRank = CARD_BATTLE_MAX_RANK + 1;
    state->lastActionWasCard = TRUE;
    return TRUE;
}

void CardBattle_BeginTurn(struct CardBattleState *state)
{
    if (!state->initialized)
        return;

    state->actionPoints = CARD_BATTLE_STARTING_AP;
    state->activeCardRank = 0;
    state->lastActionWasCard = FALSE;
    state->repeatMoveSelection = FALSE;
    state->awaitingAdditionalMove = FALSE;
    CardBattle_DrawToHand(state);
}

void CardBattle_EndRound(struct CardBattleState *state)
{
    u8 i;

    if (!state->initialized)
        return;

    for (i = 0; i < state->handCount; i++)
        DiscardCard(state, &state->hand[i]);

    state->handCount = 0;
    state->actionPoints = CARD_BATTLE_STARTING_AP;
    CardBattle_DrawToHand(state);
}
