# Phase 04: Verify migrated behavior and triage leftovers

## Overview
- **Priority**: P1
- **Effort**: 4-8h
- **Status**: in_progress
- **Depends on**: Phase 03

## Context

After feature groups are ported, verify that intended technorino behavior exists, then review remaining diffs against the old branch to catch omissions or intentionally dropped patches.

**Links:**
- Parent plan: [plan.md](./plan.md)
- Dependency: [phase-03-port-feature-groups.md](./phase-03-port-feature-groups.md)

## Key Insights

- The final migration risk is not just compile errors; it is silent feature loss.
- Aggregate commits make it easy to miss small behavior changes unless checked against a feature checklist.
- Some leftovers should become explicit follow-up tasks rather than being forced into the migration branch.

## Requirements

- Verify user-visible features, not just compilation.
- Compare migrated branch against original technorino intentionally.
- Record deferred gaps explicitly.

## Files to Modify

| File | Changes |
|------|---------|
| `plans/260325-2325-chatterino7-rebase-forward-port/reports/verification-report.md` | Capture verification results |
| `plans/260325-2325-chatterino7-rebase-forward-port/reports/follow-ups.md` | Record deferred items |

## Implementation Steps

### Step 1: Run automated verification
Build, run available tests, and fix migration regressions before manual review.

### Step 2: Run manual smoke checks
Check IPC, pinned chat, notebook/split behavior, sidebar flow, bridge impersonation, highlight channel filters, Homies loading, and a retained feature checklist from `PORTABLE_FEATURES.md`.

### Step 3: Diff review and gap triage
Compare the migrated branch against old technorino and classify leftovers as:
- missing and must-port
- intentionally dropped
- follow-up work

## Todo List
- [x] Build migrated branch repeatedly after each completed feature-group port
- [ ] Run full runtime feature smoke checklist
- [x] Produce verification report
- [x] Record deferred gaps explicitly

## Success Criteria

### Automated Verification
- [ ] Build succeeds on migration branch
- [ ] Relevant tests/checks succeed

### Manual Verification
- [ ] Feature checklist reviewed against migrated branch
- [ ] Remaining differences are explained, not accidental

## Risk Assessment

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| Silent feature loss | High | High | Use explicit checklist + diff review |
| Scope creep during cleanup | Medium | Medium | Convert non-critical leftovers into follow-up tasks |
