# Phase 01: Sidebar Window Role and Persistence

## Overview
- **Priority**: P1
- **Effort**: 4h
- **Status**: pending
- **Depends on**: None

## Context

The current codebase already supports multiple windows, but only `Main`, `Popup`, and `Attached`. A real integrated sidebar needs to be a first-class window role so it can own a separate notebook, survive app restarts via layout persistence, and expose stable identity for external window management.

**Links:**
- Parent plan: [plan.md](./plan.md)
- Window type enum: `src/widgets/Window.hpp:23`
- Window creation: `src/singletons/WindowManager.cpp:320-378`
- Layout load/save: `src/singletons/WindowManager.cpp:419-540`
- Window descriptor parsing: `src/common/WindowDescriptors.cpp:193-264`

## Key Insights

- Generic popup windows are too anonymous for the required Hyprland workflow.
- Layout persistence already exists, so the plan should extend existing descriptors rather than invent a parallel storage format.
- Sidebar should be durable like a normal top-level window, not ephemeral like a popup spawned from a split.

## Requirements

- Add a dedicated sidebar-capable window role or equivalent persisted identity.
- Persist sidebar window geometry and tabs in existing window layout save/load flow.
- Keep sidebar notebook independent from the main notebook.
- Avoid breaking generic popup behavior.

## Files to Modify

| File | Changes |
|------|---------|
| `src/widgets/Window.hpp` | Extend `WindowType` or add sidebar identity accessor/state |
| `src/widgets/Window.cpp` | Sidebar-specific initialization, title/chrome behavior hooks |
| `src/singletons/WindowManager.hpp` | Sidebar lookup/accessor APIs if needed |
| `src/singletons/WindowManager.cpp` | Create/load/save sidebar window role |
| `src/common/WindowDescriptors.hpp` | Persist sidebar role metadata if needed |
| `src/common/WindowDescriptors.cpp` | Parse/serialize sidebar role metadata |

## Implementation Steps

### Step 1: Define the sidebar role
- Decide whether to model this as a new `WindowType::Sidebar` or as persisted role metadata layered on `Popup`.
- Recommendation: prefer a distinct window role to reduce downstream ambiguity.

### Step 2: Make the role load/save correctly
- Extend window layout encode/decode paths.
- Ensure saved layouts restore a sidebar window with its own tabs.

### Step 3: Expose sidebar window lookup
- Add a `WindowManager` method to fetch/create the sidebar window.
- Ensure calling code can route IPC without scanning windows heuristically each time.

### Step 4: Preserve notebook separation
- Confirm sidebar has its own `SplitNotebook` and independent page list.
- Do not share tab containers between windows.

## Todo List

- [ ] Define sidebar window role
- [ ] Extend layout persistence for sidebar role
- [ ] Add `WindowManager` sidebar access/create helper
- [ ] Confirm independent notebook/tab ownership
- [ ] Validate existing popup behavior remains intact

## Success Criteria

### Automated Verification
- [ ] Project builds: `cmake --build . --config Release`

### Manual Verification
- [ ] Sidebar window can be created in-process
- [ ] Sidebar window can be restored after restart
- [ ] Sidebar tab list persists separately from main window tabs
- [ ] Regular popups still behave as before

## Risk Assessment

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| New window role breaks save/load of existing layouts | Medium | High | Make parsing backward compatible and default unknown roles safely |
| Sidebar modeled too similarly to popup | Medium | Medium | Give sidebar explicit role/access APIs instead of heuristic reuse |

## Next Steps

After this phase:
1. Route IPC into the new sidebar window target
2. Connect browser-focus updates to main `/watching` and sidebar tab behavior
