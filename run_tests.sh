#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
cc -std=c11 -Wall -Wextra -Werror -Isrc src/game_state.c tests/test_game_state.c -o /tmp/last_shogun_tests
/tmp/last_shogun_tests
