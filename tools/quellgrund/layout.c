// Compile for ARM, not the host. This object is never linked into the ROM.
#include "global.h"
#include "pokemon.h"

#define FIELD(t, f) __builtin_offsetof(struct t, f)
const unsigned layout[] __attribute__((section(".probe"))) = {
    FIELD(SaveBlock1, flags), FIELD(SaveBlock1, vars),
    TRAINER_FLAGS_START, FLAG_BADGE01_GET, FLAG_BADGE02_GET,
    VAR_TAL_JOURNAL - 0x4000, VAR_TAL_PEGEL - 0x4000,
    FIELD(BattlePokemon, attack), FIELD(BattlePokemon, spDefense),
    FIELD(BattlePokemon, moves), FIELD(BattlePokemon, pp), MOVE_AERIAL_ACE,
    FIELD(BattlePokemon, level), FIELD(BattlePokemon, hp), FIELD(BattlePokemon, maxHP),
    FIELD(Pokemon, hp), FIELD(Pokemon, maxHP),
};
