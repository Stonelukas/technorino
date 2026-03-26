# Phase 03: Port feature groups onto latest SevenTV base

## Overview
- **Priority**: P1
- **Effort**: 1-3d
- **Status**: in_progress
- **Depends on**: Phase 02

## Context

This is the actual migration phase. Work should proceed in small, buildable groups rather than one giant replay of the old branch.

**Links:**
- Parent plan: [plan.md](./plan.md)
- Dependency: [phase-02-inventory-feature-groups.md](./phase-02-inventory-feature-groups.md)

## Key Insights

- A forward-port is safer than a raw rebase for a 129/273 commit divergence.
- The heaviest conflicts will land in provider, settings, notebook, split, and window code.
- Cherry-pick is acceptable when a group applies mostly cleanly; manual porting is preferred when upstream internals drifted.

## Requirements

- Re-apply feature groups in dependency order.
- Keep each port step small enough to build/test independently.
- Do not pull docs/noise into runtime commits.

## Architecture

Recommended port order:
1. IPC infrastructure
2. Pinned chat plumbing/UI
3. Tier 1 retained features
4. Tier 2 retained features
5. Tier 3 retained features
6. Sidebar workflow
7. Docs and polish

## Files to Modify

| File | Changes |
|------|---------|
| Runtime source files under `src/` | Manual port/cherry-pick per feature group |
| `tools/ipc-sender/*` | Recreate tool if still applicable |
| `CMakeLists.txt` | Rewire build entries if needed |

## Implementation Steps

### Step 1: Port IPC foundation
Start with the smallest unique infrastructure that later workflows may depend on.

### Step 2: Port pinned chat flow
Bring over the Twitch event/pinned message plumbing and toast UI, adapting to current upstream provider APIs.

### Step 3: Port retained Tier features
Split large old aggregate commits into smaller units if needed to reduce conflict scope.

### Step 4: Port sidebar integration last
Do sidebar after notebook/window/split changes have stabilized, since it depends on those surfaces.

## Todo List
- [x] Port IPC foundation / sidebar IPC flow and validate build
- [x] Port pinned chat and validate build
- [x] Port selected retained Tier features in subgroups:
  - bridge impersonation
  - per-channel highlight filters
  - Homies badges/emotes
- [x] Port sidebar behavior on the migration branch
- [ ] Port remaining major feature groups (Technorino settings tab, usercard enhancements)
- [ ] Complete runtime smoke validation for all newly ported groups

## Success Criteria

### Automated Verification
- [ ] Each feature group builds before moving on
- [ ] No unresolved conflict markers remain

### Manual Verification
- [ ] Each ported feature has a focused smoke test
- [ ] Upstream-native behavior remains intact where technorino did not intentionally change it

## Risk Assessment

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| Bulk cherry-pick conflict storm | High | High | Split groups and port manually |
| API drift in Twitch/Kick providers | High | High | Adapt implementation to new APIs instead of preserving old code mechanically |
| Sidebar depends on unstable UI internals | Medium | High | Port sidebar after core UI stabilization |
