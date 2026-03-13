---
title: "Integrated Sidebar Window + Internal Watching Routing"
description: "Replace the second-process sidebar with a first-class in-process sidebar window and route browser focus updates to both sidebar tabs and the main /watching surface"
status: in_progress
priority: P1
effort: 1-2d
branch: feat/integrated-sidebar-window
tags: [windowing, ipc, watching, sidebar, hyprland]
created: 2026-03-13
---

# Integrated Sidebar Window + Internal Watching Routing

## Overview

Replace the current two-process Twitch workflow with a one-process Technorino setup that has a dedicated sidebar window, shared global settings/state, separate notebooks per window, and IPC-driven browser focus routing. On focused `zen-twitch` stream change, the sidebar should focus/create a channel tab while the main window updates its existing `/watching` channel.

## Current State Analysis

The app already supports multiple windows in one process via `WindowManager` and persisted `window-layout.json`, but there is no dedicated sidebar window role. Current IPC handling in `NativeMessaging::handleSelect` updates the watching channel and then focuses/creates a normal tab in the main window notebook. Your `dotctl twitch.ts` script currently works around missing routing by launching a second Technorino process with queue `chatterino_sidebar` and symlinking selected settings files into a separate XDG data dir.

### Key Discoveries
- `WindowManager` already creates/persists multiple windows: `src/singletons/WindowManager.cpp:320`, `:419`, `:466`
- Existing window roles are only `Main`, `Popup`, `Attached`: `src/widgets/Window.hpp:23`
- IPC select currently always targets the main notebook after updating watching: `src/singletons/NativeMessaging.cpp:328-405`
- `/watching` is already a first-class Twitch channel concept: `src/providers/twitch/TwitchIrcServer.hpp:68-70`, `src/providers/twitch/TwitchIrcServer.cpp:145-151`, `:933-937`
- Highlight/mentions behavior is process-global, so in-process sidebar should naturally feed mentions: `src/messages/MessageBuilder.cpp:2362-2381`
- Current external workflow is second-process + queue hack: `~/dotfiles/tools/dotctl/src/commands/twitch.ts:8-16`, `:105-121`, `:177-205`, `:240-256`

## Desired End State

Technorino runs as a single process with two coordinated windows:
- **Main window**: keeps normal notebook plus the existing `/watching` surface
- **Sidebar window**: separate notebook/tab set, placeable on workspace 5, targetable by Hyprland rules

A browser-focus update from `zen-twitch` triggers both:
1. main `/watching` channel updates to the focused stream
2. sidebar notebook focuses an existing matching tab or creates a new one

The external control surface remains `technorino-ipc`, but its routing semantics are extended to address both internal targets.

## What We're NOT Doing

- Not keeping the second-process sidebar architecture
- Not replacing `technorino-ipc` with a different integration mechanism
- Not depending on the browser extension for the watching workflow
- Not redesigning general window management beyond what is needed for a dedicated sidebar role
- Not changing highlight/mentions semantics beyond ensuring they still work in the new topology

## Implementation Approach

Introduce a dedicated sidebar window role in the existing multi-window architecture instead of overloading generic popups. Extend internal IPC handling so a single browser-focus event can update multiple targets: the main `/watching` channel and the sidebar notebook. Preserve external compatibility by keeping `technorino-ipc`, but extend message schema/dispatch to support explicit internal target behavior rather than queue-per-process routing.

## Phases

| # | Phase | Status | Effort |
|---|-------|--------|--------|
| 1 | [Sidebar window role and persistence](./phase-01-sidebar-window-role-and-persistence.md) | done | 4h |
| 2 | [IPC routing for sidebar + main watching](./phase-02-ipc-routing-for-sidebar-and-main-watching.md) | done | 5h |
| 3 | [Window identity, layout, and external workflow migration](./phase-03-window-identity-layout-and-external-workflow.md) | done | 3h |
| 4 | [Verification, regression checks, and polish](./phase-04-verification-regression-and-polish.md) | in_progress | 2h |

## Success Criteria

### Automated Verification
- [ ] Build passes from build dir: `cmake --build . --config Release`
- [ ] Test target builds when enabled: `cmake -DBUILD_WITH_QTKEYCHAIN=OFF -DCHATTERINO_PLUGINS=ON -DBUILD_WITH_QT6=ON -DCHATTERINO_NIGHTLY_BUILD=On -DBUILD_TESTS=ON ..`
- [ ] Tests run cleanly when applicable: `ctest --output-on-failure`

### Manual Verification
- [x] App can run with a main window and a dedicated sidebar window in one process
- [x] Main and sidebar share settings changes immediately
- [x] Sidebar keeps an independent tab list from the main window, including reopen-in-session restore
- [x] Hyprland can target the sidebar window reliably via stable identity
- [~] Browser focus change in `zen-twitch` emits the new `follow` path and updates the integrated workflow *(real `followed ...` events verified; exact in-app `/watching` + sidebar visual state still needs final eyeballing)*
- [ ] Highlighted messages seen in sidebar still surface in main mentions flow
- [x] Existing non-sidebar window behavior is not regressed in the validated Twitch workflow

## Testing Strategy

### Focused Build Checks
- Rebuild after each major phase from `build/`
- Prefer incremental compilation while touching windowing and IPC code

### Manual Scenarios
- Start Technorino with both windows present
- Move sidebar to workspace 5 and verify Hyprland rule matching
- Trigger multiple `zen-twitch` channel changes via `dotctl`
- Verify main `/watching` changes without opening/focusing a normal main tab
- Verify sidebar focuses existing tab vs creates new tab correctly
- Verify mentions/highlights still land in `/mentions`

### Regression Areas
- window layout save/load
- generic popup windows
- existing `technorino-ipc select` behavior
- `/watching` behavior outside the new workflow

## References

- Brainstorm PRD: `brainstorms/260313-2229-integrated-sidebar-window/prd.md`
- Window manager: `src/singletons/WindowManager.hpp`, `src/singletons/WindowManager.cpp`
- Window type model: `src/widgets/Window.hpp`, `src/widgets/Window.cpp`
- IPC server: `src/singletons/NativeMessaging.cpp`
- Watching channel: `src/providers/twitch/TwitchIrcServer.hpp`, `src/providers/twitch/TwitchIrcServer.cpp`
- Current external workflow: `~/dotfiles/tools/dotctl/src/commands/twitch.ts`
