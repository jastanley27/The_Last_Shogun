#include "game_state.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_initial_state_and_damage(void) {
    GameState s; game_state_init(&s);
    assert(s.health == 100 && s.max_health == 100);
    assert(s.stamina == 100 && s.max_stamina == 100 && s.level == 1);
    assert(!game_state_damage(&s, 25) && s.health == 75);
    assert(!game_state_damage(&s, 0) && s.health == 75);
    assert(game_state_damage(&s, 100) && s.health == 0);
    game_state_restore(&s, 30, 200);
    assert(s.health == 30 && s.stamina == 100);
    game_state_restore(&s, -50, -50);
    assert(s.health == 0 && s.stamina == 50);
}
static void test_progression(void) {
    GameState s; game_state_init(&s);
    game_state_gain_xp(&s, 99); assert(s.level == 1 && s.experience == 99);
    game_state_gain_xp(&s, 1);
    assert(s.level == 2 && s.experience == 0);
    assert(s.max_health == 105 && s.max_stamina == 103 && s.strength == 2);
    game_state_gain_xp(&s, 200);
    assert(s.level == 3 && s.experience == 0);
    assert(s.max_health == 110 && s.max_stamina == 106);
    game_state_gain_xp(&s, -10); assert(s.experience == 0);
}
static void test_captive_choices(void) {
    GameState s; game_state_init(&s); s.village_quest = QUEST_ACTIVE;
    assert(game_state_resolve_captive(&s, CHOICE_SPARE) == OUTCOME_SPARED);
    assert(s.captive_alive && s.honor == 2 && s.village_reputation == 2);
    assert(s.clan_reputation == -1 && (s.story_flags & 1u));
    assert(game_state_resolve_captive(&s, CHOICE_EXECUTE) == OUTCOME_NO_CHANGE);
    assert(game_state_rival_joins_player(&s));
    assert(game_state_can_enter_village(&s));
    s.honor += 3;
    assert(strcmp(game_state_epilogue(&s), "The People's Guardian") == 0);

    game_state_init(&s); s.village_quest = QUEST_ACTIVE;
    assert(game_state_resolve_captive(&s, CHOICE_EXECUTE) == OUTCOME_EXECUTED);
    assert(!s.captive_alive && s.cruelty == 3 && s.clan_reputation == 2);
    assert(!game_state_rival_joins_player(&s));
    assert(s.story_flags & (1u << 1));
    assert(strcmp(game_state_epilogue(&s), "The Iron Regent") == 0);

    game_state_init(&s); s.village_quest = QUEST_ACTIVE;
    assert(game_state_resolve_captive(&s, CHOICE_EXILE) == OUTCOME_EXILED);
    assert(s.captive_alive && s.honor == 1 && s.village_reputation == 1);
    assert(s.clan_reputation == 1 && (s.story_flags & (1u << 2)));
}
int main(void) {
    test_initial_state_and_damage();
    test_progression();
    test_captive_choices();
    puts("PASS: state, combat damage, restoration, XP progression, and all story choices");
    return 0;
}
