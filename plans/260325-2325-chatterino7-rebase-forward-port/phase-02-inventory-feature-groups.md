# Phase 02: Inventory technorino-only feature groups

## Overview
- **Priority**: P1
- **Effort**: 2-4h
- **Status**: completed
- **Depends on**: Phase 01

## Context

Before porting anything, identify what technorino actually adds beyond current SevenTV and group those changes into coherent feature buckets with dependencies.

**Links:**
- Parent plan: [plan.md](./plan.md)
- Dependency: [phase-01-prepare-workspace.md](./phase-01-prepare-workspace.md)
- Related doc: `PORTABLE_FEATURES.md`

## Key Insights

- Technorino history is already grouped into meaningful feature commits.
- Not every old patch should be ported unchanged; some may be obsolete because upstream evolved.
- Runtime behavior matters more than preserving old commit shapes verbatim.

## Requirements

- Produce a feature inventory with source commits, files, dependencies, and retention decision.
- Separate runtime features from docs/planning/history noise.
- Flag high-conflict files early.

## Architecture

Feature grouping should follow dependency order, not chronology only:
1. Core infrastructure (IPC name + IPC tool)
2. Twitch event/pinned-chat plumbing
3. Tier feature ports touching settings/UI/providers
4. Sidebar/integration behaviors
5. Docs and cleanup last

## Files to Modify

| File | Changes |
|------|---------|
| `plans/260325-2325-chatterino7-rebase-forward-port/plan.md` | Add discovered grouping decisions |
| `plans/260325-2325-chatterino7-rebase-forward-port/reports/feature-inventory.md` | Create detailed inventory |

## Implementation Steps

### Step 1: Map commits to features
Use existing technorino commits as initial groups:
- `e2853a060` — IPC name/tab switching
- `856f0b1f8` — IPC sender tool
- `361e1eec4`, `e0aa9c980` — pinned chat flow
- `849697807` — Tier 1
- `02ae481a2` — Tier 2
- `03c586847` — Tier 3
- `08dde2366` — sidebar integration

### Step 2: Map files and dependencies
For each group, list touched files, upstream overlap risk, required prerequisites, and likely validation path.

### Step 3: Decide retain/adapt/drop
For each group or subfeature:
- **retain** if still unique and valuable
- **adapt** if upstream changed the same subsystem
- **drop** if upstream superseded it or maintenance cost is too high

## Todo List
- [ ] Build detailed feature inventory report
- [ ] Mark each feature group as retain/adapt/drop
- [ ] Identify top conflict files for each group

## Success Criteria

### Automated Verification
- [ ] Inventory report exists with feature-to-commit mapping

### Manual Verification
- [ ] Port order is obvious from the inventory
- [ ] Obsolete patches are identified before implementation starts

## Risk Assessment

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| Porting obsolete patches | Medium | Medium | Make explicit retain/adapt/drop decisions |
| Hidden dependency between feature groups | High | High | Track prerequisites in inventory |
