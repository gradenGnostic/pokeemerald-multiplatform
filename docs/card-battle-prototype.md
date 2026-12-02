# Card Battle — Current Implementation

## Rules

- The first three player-party slots contribute cards to one shared randomized deck.
- Each non-empty move slot contributes three Rank 1 copies.
- The hand holds up to five cards. After a card is played, the hand is replenished from the draw pile; discarded cards are shuffled back in when the draw pile empties.
- D-pad left/right selects a card.
- SELECT merges the selected card with the card immediately to its right when move, Pokémon owner, category, and rank match.
- Rank 1 + Rank 1 becomes Rank 2; Rank 2 + Rank 2 becomes Rank 3; Rank 3 cannot merge.
- The player receives three AP per turn. Playing a card costs one AP.
- Playing a card grants 20 Energy per rank to the Pokémon that owns it, capped at 100.
- Rank 2 moves gain 25% damage; Rank 3 moves gain 50% damage.
- START activates an Ultimate when the active Pokémon has 100 Energy. It selects that Pokémon's strongest available damaging move, consumes 100 Energy only after the move is confirmed, and applies a 75% damage bonus.
- AP is currently tracked and one AP is spent when a card is committed. The multi-card action chain is not yet connected to Emerald's turn scheduler, so the current controller still executes only one card move in a normal action window. B returns from card selection to the normal move flow.

## Controls

| Input | Action |
| --- | --- |
| D-pad Left / Right | Select a card |
| A | Play the selected card |
| SELECT | Merge with the adjacent card on the right |
| START | Use the active Pokémon's Ultimate (100 Energy) |
| B | Return from card selection to the normal move flow |

## Battle integration

- The card hand is integrated into Emerald's existing move-selection and target-selection controller.
- A played card still uses the normal Emerald move execution path, preserving native move scripts, type effectiveness, abilities, PP, status effects, and target rules.
- The selected card is committed only after the target is confirmed, or immediately for moves that do not need target selection.
- A multi-card action scheduler is still outstanding. It must let the lead player battler spend remaining AP without replaying enemy actions or running end-of-turn effects multiple times.
- The normal Emerald battle AI continues to control opponents; enemy card decks and card-specific AI are not implemented.

## Team limitations

- Cards are built from the first three player-party slots.
- A card can only be played while its owning Pokémon is active. Switching to another of the first three Pokémon makes that Pokémon's cards usable on a later action.
- This does not put three Pokémon on the field simultaneously. The original Emerald single/double battle layout, battler count, sprites, healthboxes, and target rules remain unchanged.
- Link and recorded battles disable Card Battle to preserve their synchronized behavior.
- Ultimate requires at least one damaging move with PP on the active Pokémon. Status-only move sets cannot activate it yet.

## Verification status

- The code is committed on `feature/card-battle-engine`.
- A draft pull request (#3) is open so the repository's existing GBA/modern build CI can compile the changes.
- No Android workflow file was changed. The existing CI now runs its modern ROM compile before the legacy comparison, so the modern result is not skipped if the legacy build fails.
- The last recorded legacy CI run failed before compiling Card Battle sources; no run for the reordered workflow has been recorded yet.
- Emulator playtesting has not yet been completed; the feature should not be described as fully verified until the build passes and a ROM is tested in an emulator.
