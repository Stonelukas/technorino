# Core Patterns

## Scope

Use for work in providers, controllers, common utilities, singletons, settings, IPC, and networking.

## Read before editing

- `docs/system-architecture.md`
- `docs/codebase-summary.md`
- `docs/code-standards.md`
- `docs/test-and-benchmark.md` when adding or changing tests

## Expectations

- Follow existing data flow instead of bypassing layers.
- Prefer localized changes in the nearest provider/controller/singleton.
- Keep settings additions consistent with existing persistence and signal patterns.
- Avoid cross-cutting refactors unless the task explicitly needs them.

## Common decision rules

### Providers

- keep API/network logic near the existing provider module
- reuse current request and parsing helpers
- preserve platform-specific behavior boundaries (Twitch vs Kick vs shared)

### Controllers

- command, highlight, notification, and completion logic should stay in their established controller areas
- avoid leaking UI-only decisions into core controllers unless already patterned that way

### Settings and singletons

- new settings should follow the existing naming and access patterns
- consider immediate UI update paths when changing settings semantics
- preserve serialization/backward compatibility where reasonable

## Review checklist

- Does the change stay in the right architectural layer?
- Are edge cases and error paths handled?
- Are settings backward compatible or clearly migrated?
- Were tests added/updated where practical?
- Does the project still build cleanly?
