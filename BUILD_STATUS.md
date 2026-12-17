# Build status — prototype package

- Host gameplay test suite: PASS (`./tools/run_tests.sh`).
- Strict host C syntax check using a local libdragon API stub: PASS (`cc -std=c11 -Wall -Wextra -Werror -fsyntax-only ...`).
- N64 MIPS compile/link: NOT RUN in the current workspace (Docker and the MIPS cross-compiler are not installed here).
- Emulator/hardware test: NOT RUN; requires the `.z64` artifact from the GitHub Actions workflow.

The first two checks validate portable game-state logic and catch ordinary C syntax/warning problems. They do not replace the N64 cross-build or runtime test. Treat the first successful GitHub Actions ROM artifact and Ares playthrough as the next acceptance gate.
