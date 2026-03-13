# Phase 02: IPC Routing for Sidebar and Main Watching

## Overview
- **Priority**: P1
- **Effort**: 5h
- **Status**: done
- **Depends on**: Phase 01

## Context

Current IPC select handling already updates the internal watching channel but then always focuses/creates a normal tab in the main notebook. MVP needs one browser-focus event to produce two coordinated actions: update main `/watching` and focus/create a channel tab in the sidebar notebook.

**Links:**
- Parent plan: [plan.md](./plan.md)
- Current IPC select flow: `src/singletons/NativeMessaging.cpp:328-405`
- IPC sender CLI: `tools/ipc-sender/main.cpp`
- Watching channel API: `src/providers/twitch/TwitchIrcServer.hpp:68-70`, `src/providers/twitch/TwitchIrcServer.cpp:933-937`
- Current external script: `~/dotfiles/tools/dotctl/src/commands/twitch.ts:240-256`

## Key Insights

- External compatibility matters: keep `technorino-ipc` rather than replacing it.
- Internal routing needs to be explicit; today it is effectively hard-coded to the main notebook.
- The main window should update `/watching`, not focus/create a normal channel tab.
- The sidebar should keep the current focus-or-create-tab behavior.

## Requirements

- Extend IPC message handling to support explicit internal target behavior.
- Maintain the existing simple CLI surface or extend it minimally.
- On one browser-focus update, drive both main watching and sidebar selection.
- Avoid opening duplicate sidebar tabs when one already exists.

## Files to Modify

| File | Changes |
|------|---------|
| `src/singletons/NativeMessaging.hpp` | Add any new internal handler structure/methods |
| `src/singletons/NativeMessaging.cpp` | Split routing logic into main watching vs sidebar tab activation |
| `tools/ipc-sender/main.cpp` | Extend CLI/message schema if explicit targets/actions are needed |
| `src/singletons/WindowManager.hpp` | Sidebar lookup API used by IPC handler |
| `src/singletons/WindowManager.cpp` | Sidebar notebook access helper implementation |
| `~/dotfiles/tools/dotctl/src/commands/twitch.ts` | Update workflow to target the in-process sidebar/main routing model |

## Implementation Steps

### Step 1: Separate current `select` semantics
- Refactor existing `handleSelect` so watching update and tab activation are distinct operations.
- Avoid keeping the current coupling where both actions target the main notebook.

### Step 2: Define MVP IPC contract
Possible contract:
- one message/action that means “browser-focus update”
- internally dispatches to:
  - `setWatchingChannel(...)` for main
  - focus/create sidebar tab for sidebar

Alternative:
- extend CLI with explicit `--target` or additional action names
- then let `dotctl` invoke both as needed

### Step 3: Implement sidebar tab focus/create logic
- search sidebar notebook for matching Twitch channel tab
- select if found
- create tab if missing

### Step 4: Keep `/watching` behavior clean in main
- update the existing watching channel reference only
- do not create a normal tab in the main window for browser-focus changes

### Step 5: Migrate `dotctl`
- remove the second-process queue assumption for sidebar sync path
- update commands to talk to the single running Technorino instance

## Todo List

- [x] Split current IPC select behavior into explicit internal routes
- [x] Define MVP IPC contract for browser-focus sync
- [x] Implement sidebar focus-or-create logic
- [x] Update main `/watching` without normal-tab selection
- [x] Update `technorino-ipc` CLI with `follow` and `sidebar`
- [x] Update `dotctl twitch.ts` to use the new routing

## Implementation Notes

- `technorino-ipc select <channel>` remains as the compatibility path for normal main-window tab selection.
- `technorino-ipc follow <channel>` now drives the integrated browser-follow workflow: update main `/watching` and focus/create the matching sidebar tab.
- `technorino-ipc sidebar` ensures/shows the integrated sidebar window.
- IPC-driven sidebar creation/follow now queues saves so the sidebar workflow is less likely to lose state before the next debounced layout save.

## Success Criteria

### Automated Verification
- [ ] Project builds: `cmake --build . --config Release`

### Manual Verification
- [ ] Browser-focus update changes main `/watching`
- [ ] Browser-focus update focuses existing sidebar tab when present
- [ ] Browser-focus update creates new sidebar tab when absent
- [ ] No duplicate sidebar tabs created for the same channel on repeated focus updates
- [ ] Main normal tab selection is not hijacked by browser-focus updates

## Risk Assessment

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| IPC schema change breaks existing scripts | Medium | High | Keep backward compatibility or provide a thin compatibility path in `technorino-ipc` |
| Main watching update accidentally still opens a normal tab | Medium | Medium | Extract and test tab-activation vs watching-update logic separately |
| Sidebar lookup becomes brittle | Low | High | Use explicit `WindowManager` sidebar accessor rather than title scanning |

## Next Steps

After this phase:
1. Add stable WM identity and sidebar-specific window semantics
2. Validate the external Hyprland + dotctl workflow end to end
