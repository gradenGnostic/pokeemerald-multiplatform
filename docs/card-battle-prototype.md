# Card Battle Prototype — Design and Integration Notes

## Current scope

This branch introduces the first isolated card-battle rules module. It does NOT replace the existing battle controller yet. Keeping the rules engine isolated lets us test card behavior before changing the original battle state machine, battle scripts, or GBA battle UI.

## Agreed player-facing rules

- Three player Pokémon contribute cards to one shared hand.
- Five cards are drawn at the start of a round.
- The deck is built from the four moves in each Pokémon's moveset; each move contributes three Rank 1 copies.
- The hand is shuffled/randomized from that deck.
- Two adjacent cards merge only when move, Pokémon owner, category, and rank all match.
- Rank 1 + Rank 1 becomes Rank 2; Rank 2 + Rank 2 becomes Rank 3; Rank 3 cannot merge.
- The player receives three Action Points per round. Playing any card costs one AP.
- Playing a card grants Energy to the Pokémon that owns it: 20 per rank, capped at 100.
- An Ultimate is ready at 100 Energy and consumes all 100 Energy when used.
- At round end, unplayed cards are discarded, the hand is refilled to five, and AP resets to three. The discard pile is shuffled back into the draw pile when needed.

## Module API

include/card_battle.h exposes the card state and these operations:

- CardBattle_Init: build and shuffle a deck from three move sets, then draw the opening hand.
- CardBattle_DrawToHand: draw until the hand has five cards or no cards remain.
- CardBattle_MergeAdjacent: merge the card at leftIndex with its immediate right neighbor.
- CardBattle_PlayCard: spend one AP, return the card for the battle controller to execute, discard it, and grant Energy.
- CardBattle_UseUltimate: consume 100 Energy for one Pokémon.
- CardBattle_EndRound: discard the remaining hand, reset AP, and draw the next hand.

## Deliberate limitations in this first milestone

- The module only manages card rules and resources. It does not yet animate cards or call move battle scripts.
- Three active Pokémon on the field is a separate battle-engine change. Emerald's original battler/controller model and battle UI are built around its existing single/double/multi battle layouts; changing that safely requires coordinated work in battler counts, party indexing, target selection, sprites, healthboxes, scripts, and AI.
- Ultimate effects are not yet defined; the caller must map each Pokémon to an Ultimate move/effect.
- Link battles and recorded battles are not supported by this prototype.
- The deck builder currently reads the first four move slots for each of the three selected Pokémon.

## Next integration milestone

1. Add a battle mode flag and initialize the card state only for supported trainer/wild battles.
2. Add a card selection UI using existing battle windows and sprites.
3. Connect CardBattle_PlayCard to the normal move execution path so type effectiveness, abilities, damage, and status effects remain native Emerald behavior.
4. Add an explicit three-Pokémon active-party model and target rules after the card flow works in a safe single-active test battle.
5. Add trainer AI, enemy card logic, and Ultimate effects.

## Engine integration progress

The card state is now owned by the battle engine as `gCardBattleState`. At the start of a local, non-recorded battle, the engine reads the first three player-party slots, copies their four move slots into the shared deck, and draws the opening hand. Empty slots and Eggs contribute no cards. Link and recorded battles explicitly disable this mode so their original synchronized behavior is unchanged.

This is an integration milestone, not yet a playable card UI: player input still uses Emerald's original move-selection controller, and no card is executed from the hand yet. The next code milestone is to add a battle command/menu that displays the five-card hand, supports left/right selection and adjacent merging, then routes a played card's move through Emerald's existing move execution path.

## Current controller prototype

The player move-selection controller now opens a basic card-hand input path for local battles:

- D-pad left/right changes the selected hand card.
- SELECT attempts to merge the selected card with the card immediately to its right; the existing merge rules still require identical move, Pokémon slot, category, and rank.
- A selects a card and routes its move through Emerald's existing move-selection/target-selection response, so the normal battle engine remains responsible for damage, type effectiveness, abilities, and status effects.
- The selected card is only removed and its Energy granted after target confirmation (or immediately for moves that do not require target selection).
- The hand is replenished after a card is played, and AP is reset at the start of the next player move-selection phase.

## Known limits of this slice

This is a controller prototype, not the finished Reverse: 1999-style battle system. The vanilla Emerald battle engine still permits only its normal one move action per battler turn. Cards belonging to a Pokémon that is not currently active cannot yet be played; the three-Pokémon shared deck is present, but simultaneous three-Pokémon field participation and cross-Pokémon card execution are not implemented. Ultimate activation, enemy card AI, and a dedicated five-card visual layout also remain future work. This code has not yet been compiled or tested in an emulator.

## Latest controller feedback

The selected-card preview now displays the move name in the main battle message window and the card rank, remaining AP, and owning Pokémon's Energy in the move-type window. This is a compact text preview using existing battle windows; it is not yet a five-card graphical row.

