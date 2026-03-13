# Phase 04: Verification, Regression, and Polish

## Overview
- **Priority**: P1
- **Effort**: 2h
- **Status**: in_progress
- **Depends on**: Phase 03

## Context

This feature crosses window management, IPC, external workflow integration, and special Twitch channel behavior. Final value depends on verifying the real user workflow, not just compilation.

**Links:**
- Parent plan: [plan.md](./plan.md)
- Build guidance: `.trellis/spec/guides/build-and-verify.md`
- Brainstorm PRD: `brainstorms/260313-2229-integrated-sidebar-window/prd.md`

## Key Insights

- This feature’s real success criterion is the workspace workflow, not just internal correctness.
- Mentions/highlights should be rechecked explicitly because the app topology is changing from two processes to one.
- Regression risk is highest around window restore/save and existing IPC behavior.

## Requirements

- Verify the end-to-end main + sidebar + Zen + Hyprland workflow.
- Check regressions in normal window creation, popup behavior, and IPC selection.
- Document any necessary operational notes.

## Files to Modify

| File | Changes |
|------|---------|
| Plan/report docs | Record validation results |
| Code files from prior phases | Small fixes only if verification uncovers issues |

## Implementation Steps

### Step 1: Full build/test pass
- Build from existing build dir
- If needed, enable test target and run targeted tests

### Step 2: End-to-end workflow validation
- Launch Technorino
- Ensure main + sidebar windows exist in one process
- Trigger Zen stream changes and observe both targets
- Verify Hyprland rule targeting and workspace placement

### Step 3: Mentions/highlights regression pass
- Trigger a sidebar highlight-producing scenario
- verify main `/mentions` still receives the surfaced highlight

### Step 4: Final polish
- resolve naming/tooltips/title issues
- clean up compatibility behavior in `technorino-ipc` / `dotctl`

## Todo List

- [x] Build passes cleanly
- [x] Tests run where applicable
- [x] One-process main + sidebar workflow verified
- [x] Sidebar WM identity verified with Hyprland
- [~] Browser-focus sync verified for both targets
- [ ] Mentions/highlights regression checked
- [x] Docs/notes updated

## Verification Notes

### Automated checks completed
- [x] `cmake --build . --config Release`
- [x] `ctest --output-on-failure` *(no tests are configured in the current build tree)*
- [x] `./tools/ipc-sender/technorino-ipc` prints updated usage including `sidebar`
- [x] `./tools/ipc-sender/technorino-ipc sidebar` executes without CLI argument-contract failure
- [x] `bun run check` in `~/dotfiles/tools/dotctl`
- [x] `bun run src/cli.ts twitch help` reflects the integrated-sidebar workflow
- [x] `bun run check` still passes after the final `start` / `stop` / `start-chat` command semantics update

### Manual checks still required
- [x] Launch Technorino and confirm main + sidebar exist in one process
- [x] Confirm Hyprland can consistently target/place the ` - Sidebar` window
- [~] Confirm Zen title changes drive both `/watching` and sidebar tab focus/create *(verified that a real Zen title change emitted `followed asmongold` through the tab-sync process; the exact internal `/watching` tab state and sidebar notebook selection still need in-app confirmation)*
- [ ] Confirm highlights generated from sidebar activity surface in main mentions flow
- [ ] Confirm legacy `technorino-ipc select <channel>` behavior still feels normal in day-to-day use

### Live validation findings
- [x] `technorino-ipc sidebar` created/ensured a second in-process Technorino window
- [x] Hyprland reports two `com.chatterino.chatterino` clients with distinct titles:
  - workspace 3: `Technorino 7.5.4 - stonelukas`
  - workspace 5: `Technorino 7.5.4 - Sidebar - stonelukas`
- [x] Live verification uncovered and fixed a real bug in `~/dotfiles/tools/dotctl/src/commands/twitch.ts`: sidebar discovery was matching class `technorino`, but Hyprland reports `com.chatterino.chatterino`
- [x] `./tools/ipc-sender/technorino-ipc follow paja` executed cleanly against the running instance
- [x] `bun run src/cli.ts twitch restart-zen` successfully relaunched Zen and preserved the integrated sidebar layout flow
- [x] A managed foreground `dotctl twitch tab-sync` process observed a real Zen title transition and logged `dotctl twitch tab-sync: followed asmongold`
- [x] Live verification uncovered and fixed a stale-installed-binary issue: `dotctl` was initially resolving an old `~/.local/bin/technorino-ipc` that did not support `follow` / `sidebar`
- [x] Live verification uncovered and fixed layout regressions so workspace 5 now settles as Zen large-left and sidebar narrow-right, and `fix` no longer makes Zen smaller
- [x] Live verification uncovered and fixed a reopen-in-session regression: closing only the sidebar while main Technorino stayed running used to discard the sidebar tab set; reopening now restores the cached sidebar descriptor instead of creating a fresh empty sidebar
- [x] Final `dotctl twitch` semantics were polished so `start` launches Technorino if needed, `stop` also closes the integrated sidebar, and `start-chat` replaces the earlier `restart-chat` naming

## Success Criteria

### Automated Verification
- [ ] `cmake --build . --config Release`
- [ ] If enabled: `ctest --output-on-failure`

### Manual Verification
- [ ] Sidebar window is separate but in-process
- [ ] Main `/watching` follows focused Zen stream
- [ ] Sidebar focuses/creates matching channel tabs
- [ ] Sidebar highlights still appear in main mentions flow
- [ ] Hyprland can distinguish and place sidebar reliably
- [ ] Normal main-window use is not degraded

## Risk Assessment

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| Hidden regressions in IPC selection behavior | Medium | Medium | Manually test existing `technorino-ipc` workflows beyond Twitch sync |
| Mentions flow differs from expectation | Low | High | Validate with explicit highlight scenarios before declaring done |

## Next Steps

After this phase:
1. Ready for implementation execution
2. Break out follow-up polish tasks if the MVP lands but secondary niceties remain
