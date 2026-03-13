# Brainstorm: Integrated sidebar window

## Goal
Turn the current separate sidebar Technorino instance into a sidebar-like window that is part of the main Technorino app, so both views share settings and internal state while still preserving sidebar-specific tabs and existing `technorino-ipc`-based browser integration.

## What I Already Know
- You currently run two Technorino instances: a main instance on workspace 3 and a sidebar/chat instance on workspace 5.
- The current problem is that the two instances have independent settings.
- The sidebar should keep its own list of open tabs.
- IPC should still use the `technorino-ipc` binary for integration.
- Your browser/stream integration scripts live at `~/dotfiles/tools/dotctl/src/commands/twitch.ts`.
- Highlighted tabs in the sidebar should also appear in the mentions tab in the main window.
- The app already supports multiple windows in one process via `WindowManager` + `Window` + saved window layouts.
- Highlighting/mentions are already app-global within a single process, so a one-process sidebar likely solves the mentions-sync requirement naturally.
- Current IPC `select` handling is hard-wired to the main window notebook, so IPC targeting would need extension for a sidebar window/notebook.
- The current dotctl workflow launches a second process with a separate queue (`chatterino_sidebar`) and symlinks only some settings files into a second XDG data dir.
- Existing window types are `Main`, `Popup`, and `Attached`; there is no dedicated sidebar window role yet.
- Technorino already has a `/watching` channel/tab concept, but the current workflow depends on the browser extension and is unreliable for this use case.
- Your desired main-window workflow is watching-like behavior driven by focused stream changes in `zen-twitch`, but without relying on the browser extension.
- Existing normal Technorino windows are not easily distinguishable for Hyprland rules because they share the same class/title shape, so an integrated sidebar needs stable window identity.

## Assumptions (to validate)
- The best solution is likely one process with multiple windows rather than cross-process state sync.
- The sidebar window should be independently placeable and persistent like a normal Technorino window.
- Tab state should be isolated per window/notebook, but highlights/mentions should remain global within the process.

## Open Questions
- Should the sidebar be a dedicated window mode or just a normal extra Technorino window with a special preset/layout?
- How strict should the separation be between main-window tabs and sidebar tabs?
- Should the sidebar window expose the full UI, or a reduced chrome/minimal mode?

## Requirements (evolving)
- Replace the second-instance workflow with an integrated sidebar-like window in the same app/process.
- Sidebar window keeps its own tabs.
- Existing `technorino-ipc` integration remains the control surface.
- Sidebar highlights should flow into the main mentions experience.
- Browser-focus-driven stream changes from `zen-twitch` should drive an internal watching-like workflow without relying on the browser extension.
- The integrated sidebar window must expose stable window identity so Hyprland rules can target it reliably.
- When the focused stream changes in `zen-twitch`, both Technorino surfaces should update:
  - the sidebar should keep its current behavior: focus the matching tab or create a new tab
  - the main window should change the channel shown by the existing `/watching` tab/channel

## Acceptance Criteria (evolving)
- [ ] User can keep a sidebar-style Technorino window on a different workspace without launching a second process.
- [ ] Main and sidebar views share settings.
- [ ] Sidebar maintains its own tabs.
- [ ] Existing IPC/browser workflow still targets the running app via `technorino-ipc`.
- [ ] A highlight in the sidebar is reflected in the main window's mentions experience.
- [ ] Focus changes in `zen-twitch` can drive a watching-like Technorino workflow without requiring the browser extension.
- [ ] On `zen-twitch` focus change, the sidebar focuses an existing matching tab or creates a new one.
- [ ] On `zen-twitch` focus change, the main window updates the existing `/watching` channel/tab instead of opening/focusing a normal channel tab.
- [ ] The integrated sidebar window can be targeted reliably by Hyprland rules.

## Out of Scope (explicit)
- Implementing the feature during brainstorm.
- Replacing `technorino-ipc` with a different external integration mechanism.

## Technical Notes
- `WindowManager` already supports multiple windows and persists them in `window-layout.json`.
- `NativeMessaging::handleSelect` currently updates the watching channel and then selects/creates a tab in the main window notebook.
- `technorino-ipc` currently only supports `select <channel>` plus optional `--queue NAME`; no first-class target window semantics yet.
- `dotctl twitch.ts` currently launches a second process with queue `chatterino_sidebar`, syncs a subset of settings via symlinks, and routes browser-driven selects to that queue.
- `MessageBuilder` + app-global highlight settings suggest mentions/highlight propagation should work naturally inside one process.
- Need a stable sidebar window identity surface for Hyprland (title/app-id/class/role strategy to be determined in planning).
- MVP likely needs IPC semantics split into at least two internal actions:
  - update `/watching` target in the main window
  - focus/create channel tab in the sidebar window
