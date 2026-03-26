# Feature Inventory Report

Initial migration grouping derived from current technorino commits and repository analysis.

## Proposed Feature Groups

> Checkpoint note — 2026-03-26: the first-pass upstream migration branch now has committed ports for sidebar IPC flow, pinned chat, bridge impersonation, per-channel highlight filters, and Homies. The remaining major gaps are no longer just generic Tier buckets; the next concrete feature groups are Technorino settings tab and usercard enhancements.

| Group | Source commits | Initial disposition | Notes |
|------|----------------|---------------------|-------|
| IPC foundation | `e2853a060`, `856f0b1f8` | retain-first | Strong candidate for minimal viable migration |
| Pinned chat flow | `361e1eec4`, `e0aa9c980` | retain-first/adapt | Provider/API drift likely in Twitch plumbing |
| Tier 1 ports | `849697807` | retain/adapt | Large aggregate commit; should be split before porting |
| Tier 2 ports | `02ae481a2` | selective/adapt | Settings/UI heavy; migrate only the minimal high-value subset first |
| Tier 3 ports | `03c586847` | selective/adapt | Likely follow-up heavy unless specific subfeatures prove essential |
| Sidebar integration | `08dde2366` | defer-allowed | High overlap with notebook/window/split surfaces; validated as deferrable |
| Docs/plans/history | multiple docs commits | retain-alongside | Keep in scope during migration, but do not let docs block runtime parity |

## High-Conflict Surfaces

- `src/widgets/splits/*`
- `src/widgets/helper/NotebookTab*`
- `src/widgets/Window*`
- `src/providers/twitch/*`
- `src/providers/kick/*`
- `src/singletons/Settings*`
- `src/widgets/dialogs/UserInfoPopup*`
- `CMakeLists.txt`

## Recommended Port Order

1. IPC foundation
2. Pinned chat plumbing/UI
3. Tier 1 subfeatures
4. Tier 2 subfeatures
5. Tier 3 subfeatures
6. Sidebar integration
7. Docs and cleanup

## Validation Outcome

Validation completed on 2026-03-25 via `interview`.

- Primary strategy: controlled forward-port from latest `SevenTV/chatterino7`
- First branch target: minimal viable migration first
- Sidebar: explicitly deferrable
- History: clean new migration commits preferred
- Docs/plans: stay in scope alongside runtime migration

See `migration-matrix.md` for the concrete keep/defer/drop recommendations and port method per feature group.
