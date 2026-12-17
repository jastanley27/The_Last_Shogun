#ifndef LAST_SHOGUN_GAME_STATE_H
#define LAST_SHOGUN_GAME_STATE_H
#include <stdbool.h>
#include <stdint.h>

typedef enum { CHOICE_NONE=0, CHOICE_SPARE, CHOICE_EXECUTE, CHOICE_EXILE } CaptiveChoice;
typedef enum { QUEST_UNSEEN=0, QUEST_ACTIVE, QUEST_RESOLVED } QuestState;
typedef struct {
    int16_t health, max_health;
    int16_t stamina, max_stamina;
    int16_t experience;
    uint8_t level;
    uint8_t strength, agility, endurance, discipline, spirit;
    int8_t village_reputation;
    int8_t clan_reputation;
    int8_t honor;
    uint8_t cruelty;
    bool protected_village;
    bool accepted_assassination;
    bool kept_promise;
    bool rival_alive;
    bool captive_alive;
    CaptiveChoice captive_choice;
    QuestState village_quest;
    uint32_t story_flags;
} GameState;

typedef enum { OUTCOME_NO_CHANGE=0, OUTCOME_SPARED, OUTCOME_EXECUTED, OUTCOME_EXILED } ChoiceOutcome;

void game_state_init(GameState *s);
void game_state_gain_xp(GameState *s, int amount);
bool game_state_damage(GameState *s, int amount);
void game_state_restore(GameState *s, int hp, int stamina);
ChoiceOutcome game_state_resolve_captive(GameState *s, CaptiveChoice choice);
bool game_state_can_enter_village(GameState const *s);
bool game_state_rival_joins_player(GameState const *s);
const char *game_state_epilogue(GameState const *s);
#endif
