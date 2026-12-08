# Technorino

Personal Chatterino7 fork built with C++ and Qt6, using CMake. Consult the relevant `BUILDING_ON_*` guide and affected source/tests for build work; `docs/` and `.trellis/` carry project-specific workflow context.

## Integrated sidebar

- The Twitch workspace uses one running Technorino instance with an integrated sidebar.
- The sidebar is a separate window role with title suffix ` - Sidebar`, not part of the main notebook/tab set.
- Preserve the established `technorino-ipc` workflow: `select <channel>` activates the main tab; `follow <channel>` follows the browser into main `/watching` plus sidebar focus/create; `sidebar` ensures/shows the sidebar.
- Closing only the sidebar must preserve its tab layout for reopen in the same app session.
- Verify IPC syntax against the current sender/call sites before invoking it; README examples may describe a different interface. A source change does not authorize controlling the running client or sending chat messages.
- When these semantics change, update the affected top-level `docs/` and Trellis references together.

Use verification appropriate to the affected behavior and existing build configuration. Do not impose a planner/researcher/tester/reviewer procession or arbitrary file-size limits on every edit.

This locally maintained guide replaces the former generic ClaudeKit-generated overview; retain the sidebar contracts if generator tooling is used again.

## Retired local toolkit

Selected copied skills were intentionally removed from this project's `.claude/skills/` tree. Historical catalogs, commands, archived workflows, and installer manifests do not authorize restoring, reinstalling, relinking, or substituting home/other-project copies. Check local availability before a skill-dependent step; report a retired capability unavailable and stop that step unless the user explicitly authorizes a replacement. Preserve the remaining skills and application workflows.
