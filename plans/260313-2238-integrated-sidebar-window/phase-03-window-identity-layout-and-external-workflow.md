# Phase 03: Window Identity, Layout, and External Workflow

## Overview
- **Priority**: P1
- **Effort**: 3h
- **Status**: done
- **Depends on**: Phase 02

## Context

The integrated sidebar is only useful if Hyprland can reliably target it. The current issue with generic windows is that they share class/title characteristics, which makes window rules brittle. This phase gives the sidebar a stable identity surface and aligns the external workflow with that identity.

**Links:**
- Parent plan: [plan.md](./plan.md)
- Current window title behavior: `src/widgets/Window.cpp:790-808`
- Existing external workflow: `~/dotfiles/tools/dotctl/src/commands/twitch.ts`
- Window creation: `src/singletons/WindowManager.cpp:320-378`

## Key Insights

- Stable WM identity is an MVP requirement, not a polish task.
- Title-only distinction may be enough for Hyprland, but planning should verify whether Qt/Linux app-id/class customization is needed.
- The current dotctl script already handles workspace placement and resizing; it mainly needs a better target than “second process with another queue”.

## Requirements

- Sidebar window exposes a stable identity usable in Hyprland window rules.
- Main and sidebar titles/identity are distinguishable.
- External workflow no longer depends on a second process or separate XDG settings tree.

## Files to Modify

| File | Changes |
|------|---------|
| `src/widgets/Window.cpp` | Sidebar title/identity behavior |
| `src/widgets/Window.hpp` | Sidebar role introspection if needed |
| `src/singletons/WindowManager.cpp` | Sidebar creation policy |
| `~/dotfiles/tools/dotctl/src/commands/twitch.ts` | Replace second-process sidebar launch/queue logic |
| Repo docs if needed | Document new sidebar/workflow expectations |

## Implementation Steps

### Step 1: Pick identity surface
Options to validate during implementation:
- dedicated window title suffix/prefix (lowest effort)
- distinct object role / WM window role if available through Qt/Hyprland
- distinct app-id/class if feasible without process split

### Step 2: Make sidebar discoverable by external rules
- ensure identity is deterministic across launches
- ensure layout restore preserves that identity

### Step 3: Update dotctl workflow
- remove sidebar process bootstrap/symlink code paths if no longer needed
- keep placement/layout logic, but target the integrated sidebar window
- keep stream-follow behavior via `technorino-ipc`

### Step 4: Document the workflow
- note how the sidebar is created/restored
- note how Hyprland should match it
- note how browser-follow sync now works without extension dependency

## Todo List

- [x] Choose sidebar identity strategy
- [x] Implement stable identity in Technorino window creation/title logic
- [x] Update `dotctl` to target integrated sidebar window
- [x] Remove second-process sidebar assumptions from external workflow
- [x] Document the new workflow

## Implementation Notes

- Stable sidebar identity uses the normal Chatterino/Technorino class (`com.chatterino.chatterino`) plus a deterministic title suffix: ` - Sidebar`.
- Hyprland rule support was added outside this repo in `~/dotfiles/hypr/custom/apps/general.conf` so sidebar windows map directly to workspace 5.
- `dotctl twitch` now uses the single running Technorino instance instead of a second-process sidebar.
- The external command surface was cleaned up to use `start-chat` rather than the older `restart-chat` name.
- Layout logic was validated live so workspace 5 ends up with Zen large on the left and the sidebar narrow on the right, and `fix` no longer compounds sizing errors.

## Success Criteria

### Automated Verification
- [ ] Project builds: `cmake --build . --config Release`

### Manual Verification
- [ ] Hyprland can target sidebar reliably on startup and restore
- [ ] Sidebar lands on workspace 5 using rule-based workflow
- [ ] No second Technorino process is launched for the Twitch workspace workflow
- [ ] Existing main window behavior remains normal outside the watching sync path

## Risk Assessment

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| Qt/Hyprland identity surface is weaker than expected | Medium | High | Start with deterministic window title strategy, escalate to deeper role metadata if needed |
| dotctl migration leaves stale second-process assumptions | Medium | Medium | Remove/replace launch code in one focused pass and test the entire start flow |

## Next Steps

After this phase:
1. Run integrated manual verification pass
2. Fix regressions in windowing, watching, or mentions behavior
