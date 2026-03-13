# Backend Specs

Use this area for **core application logic** guidance.

## Treat "backend" as

- `src/providers/`
- `src/controllers/`
- `src/common/`
- `src/singletons/`
- IPC, settings serialization, networking, command handling

## Read these repo docs first

- `docs/code-standards.md`
- `docs/system-architecture.md`
- `docs/codebase-summary.md`
- `docs/test-and-benchmark.md`

## Available spec files

- `core-patterns.md` — provider/controller/settings architecture notes

## Current backend workflow note

- The integrated Twitch sidebar spans `src/singletons/WindowManager*`, `src/common/WindowDescriptors*`, and `src/singletons/NativeMessaging*`.
- Browser-follow automation is expected to use `technorino-ipc follow <channel>` plus `technorino-ipc sidebar` for ensuring/showing the sidebar window.
- Sidebar reopen behavior must preserve cached tabs during the same running Technorino session, not just across full app restarts.

## Add more when patterns repeat

Examples:
- `settings.md`
- `commands.md`
- `providers.md`
- `networking.md`
