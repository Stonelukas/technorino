# Phase 01: Prepare clean migration workspace

## Overview
- **Priority**: P1
- **Effort**: 30m
- **Status**: pending
- **Depends on**: none

## Context

Migration work should not happen on the current noisy tree. This phase establishes a clean base and preserves the current technorino state so experimentation is reversible.

**Links:**
- Parent plan: [plan.md](./plan.md)

## Key Insights

- Current worktree has tracked modifications and a very large set of untracked files.
- Migration will be safer in a separate worktree or fresh branch rooted at `seventv/chatterino7`.
- A literal rebase experiment may still be useful, but only after a clean preservation point exists.

## Requirements

- Preserve current technorino branch state safely.
- Create a clean branch/worktree from `seventv/chatterino7`.
- Keep original technorino branch available for diffing and reference.

## Files to Modify

| File | Changes |
|------|---------|
| git refs/worktrees | Create migration branch/worktree only |
| `plans/260325-2325-chatterino7-rebase-forward-port/*` | Update status as work progresses |

## Implementation Steps

### Step 1: Preserve current state
- Record current branch SHA.
- Ensure any local-only runtime noise is not mixed into migration commits.
- Optionally create a safety tag or branch pointing at current technorino tip.

### Step 2: Create clean migration workspace
- Fetch latest `SevenTV/chatterino7`.
- Create `migration/chatterino7-forward-port` from `seventv/chatterino7`.
- Prefer a new worktree so old/new trees can be diffed side-by-side.

### Step 3: Optional rebase probe
- Run a short-lived rebase/cherry-pick probe only to measure conflict hotspots.
- Abort probe once conflict shape is understood.

## Todo List
- [x] Record preservation point for current technorino (`technorino-safety-20260325` at `6ff8a96d8`)
- [x] Create clean migration branch/worktree from latest SevenTV (`migration/chatterino7-forward-port` at `/home/stonelukas/Dev/technorino-ch7-migration`)
- [x] Confirm both old and new trees are available for side-by-side comparison

## Success Criteria

### Automated Verification
- [ ] New branch exists and points to latest `seventv/chatterino7`
- [ ] Existing technorino branch preserved by ref/tag/branch

### Manual Verification
- [ ] Developer can compare old and new trees without disturbing original state

## Risk Assessment

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| Migration starts from dirty tree | High | High | Use fresh worktree rooted at SevenTV |
| Lose reference to old state | Low | High | Create explicit safety ref/tag |
