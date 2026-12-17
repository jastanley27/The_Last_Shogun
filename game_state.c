#include "game_state.h"
#include <string.h>

void game_state_init(GameState *s) {
    memset(s, 0, sizeof(*s));
    s->max_health = s->health = 100;
    s->max_stamina = s->stamina = 100;
    s->level = 1;
    s->strength = s->agility = s->endurance = s->discipline = s->spirit = 1;
    s->rival_alive = true;
    s->captive_alive = true;
    s->village_quest = QUEST_UNSEEN;
}

void game_state_gain_xp(GameState *s, int amount) {
    if (!s || amount <= 0) return;
    s->experience += (int16_t)amount;
    while (s->experience >= (int)s->level * 100 && s->level < 99) {
        s->experience -= (int)s->level * 100;
        ++s->level;
        ++s->strength;
        ++s->max_health;
        s->max_health += 4;
        s->max_stamina += 3;
        s->health = s->max_health;
        s->stamina = s->max_stamina;
    }
}

bool game_state_damage(GameState *s, int amount) {
    if (!s || amount <= 0) return false;
    s->health = (int16_t)(s->health - amount);
    if (s->health < 0) s->health = 0;
    return s->health == 0;
}

void game_state_restore(GameState *s, int hp, int stamina) {
    if (!s) return;
    s->health += (int16_t)hp;
    s->stamina += (int16_t)stamina;
    if (s->health > s->max_health) s->health = s->max_health;
    if (s->stamina > s->max_stamina) s->stamina = s->max_stamina;
    if (s->health < 0) s->health = 0;
    if (s->stamina < 0) s->stamina = 0;
}

ChoiceOutcome game_state_resolve_captive(GameState *s, CaptiveChoice choice) {
    if (!s || s->captive_choice != CHOICE_NONE || s->village_quest != QUEST_ACTIVE)
        return OUTCOME_NO_CHANGE;
    s->captive_choice = choice;
    s->village_quest = QUEST_RESOLVED;
    switch (choice) {
    case CHOICE_SPARE:
        s->captive_alive = true;
        s->honor += 2;
        s->village_reputation += 2;
        s->clan_reputation -= 1;
        s->story_flags |= (1u << 0); /* spared captive */
        return OUTCOME_SPARED;
    case CHOICE_EXECUTE:
        s->captive_alive = false;
        s->honor -= 2;
        s->cruelty += 3;
        s->clan_reputation += 2;
        s->story_flags |= (1u << 1); /* executed captive */
        return OUTCOME_EXECUTED;
    case CHOICE_EXILE:
        s->captive_alive = true;
        s->honor += 1;
        s->village_reputation += 1;
        s->clan_reputation += 1;
        s->story_flags |= (1u << 2); /* exiled captive */
        return OUTCOME_EXILED;
    default:
        s->captive_choice = CHOICE_NONE;
        s->village_quest = QUEST_ACTIVE;
        return OUTCOME_NO_CHANGE;
    }
}

bool game_state_can_enter_village(GameState const *s) {
    return s && (s->protected_village || s->village_reputation >= 0);
}

bool game_state_rival_joins_player(GameState const *s) {
    return s && s->rival_alive && s->honor >= 2 && s->clan_reputation <= 0;
}

const char *game_state_epilogue(GameState const *s) {
    if (!s) return "Unknown path";
    if (s->cruelty >= 3 && s->clan_reputation >= 2) return "The Iron Regent";
    if (s->honor >= 3 && s->village_reputation >= 2) return "The People's Guardian";
    if (s->honor <= -2) return "The Dishonored Blade";
    return "The Wandering Ronin";
}
