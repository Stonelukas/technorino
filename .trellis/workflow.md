# Development Workflow

This document defines the Trellis workflow for **technorino**.

## Core Principles

1. **Read before write** — understand nearby code and the relevant docs before editing.
2. **Follow project docs** — prefer the repo's `docs/` over assumptions.
3. **One task at a time** — keep `.trellis/.current-task` accurate.
4. **Verify before commit** — format, build, and test the affected scope.
5. **Journal progress** — leave a clear trail for the next session.

## Key Project References

Read these first for most non-trivial tasks:

- `README.md`
- `docs/code-standards.md`
- `docs/system-architecture.md`
- `docs/codebase-summary.md`
- `.claude/rules/development-rules.md`

## Trellis File Structure

```text
.trellis/
├── workflow.md
├── .developer
├── .current-task
├── .gitignore
├── spec/
│   ├── frontend/      # Qt widgets, settings pages, UI interaction
│   ├── backend/       # Providers, controllers, networking, settings
│   └── guides/        # Review, verification, architecture, debugging
├── scripts/
│   ├── get-context.sh
│   ├── start-session.sh
│   └── task.sh
├── tasks/
│   ├── YYMMDD-HHMM-task-name/
│   │   ├── task.json
│   │   ├── prd.md
│   │   └── context/
│   └── archive/
└── workspace/{developer}/
    ├── index.md
    └── journal-N.md
```

## Starting Work

1. Start the Trellis session helper:
   ```bash
   ./.trellis/scripts/start-session.sh
   ```
   Or run the context script directly:
   ```bash
   ./.trellis/scripts/get-context.sh
   ```
2. Read the relevant Trellis spec indexes:
   - `.trellis/spec/frontend/index.md`
   - `.trellis/spec/backend/index.md`
   - `.trellis/spec/guides/index.md`
3. Read any task PRD referenced by `.trellis/.current-task`.
4. Decide whether the work is:
   - **question** → answer directly
   - **trivial fix** → edit directly
   - **simple task** → quick confirm, then implement
   - **complex task** → create/continue a Trellis task first

## Task Workflow

### 1. Create a task

```bash
TASK=$(./.trellis/scripts/task.sh create "Improve pinned message toast" --slug pinned-message-toast)
```

### 2. Initialize context

Use one of these context types:

- `frontend` — Qt widgets, pages, notebook/split UI, interactions
- `backend` — providers, controllers, networking, settings, IPC
- `fullstack` — changes that cross UI + core logic

```bash
./.trellis/scripts/task.sh init-context "$TASK" fullstack
```

### 3. Write requirements

Create `prd.md` inside the task directory with:

- Goal
- Requirements
- Acceptance criteria
- Technical notes
- Risks / edge cases

### 4. Activate the task

```bash
./.trellis/scripts/task.sh start "$TASK"
```

### 5. Implement

While implementing:

- keep changes focused
- follow naming + layout conventions from `docs/code-standards.md`
- mirror existing patterns from nearby files
- update docs when behavior or workflow changes
- if the Twitch workspace or integrated sidebar semantics change, update `docs/`, `AGENTS.md`, and the Trellis specs in the same pass

### 6. Verify

Pick the smallest honest verification set that covers the change.

**Format touched C++ files**
```bash
clang-format -i path/to/file.cpp path/to/file.hpp
```

**Configure + build**
```bash
cmake -DBUILD_WITH_QTKEYCHAIN=OFF -DCHATTERINO_PLUGINS=ON -DBUILD_WITH_QT6=ON -DCHATTERINO_NIGHTLY_BUILD=On ..
cmake --build . --config Release
```

**Run tests when behavior changes or tests were added**
```bash
cmake -DBUILD_WITH_QTKEYCHAIN=OFF -DCHATTERINO_PLUGINS=ON -DBUILD_WITH_QT6=ON -DCHATTERINO_NIGHTLY_BUILD=On -DBUILD_TESTS=ON ..
cmake --build . --target ctest
ctest --output-on-failure
```

### 7. Finish the task

```bash
./.trellis/scripts/task.sh finish
```

### 8. Record the session

Add a journal in:

```text
.trellis/workspace/stonelukas/
```

Include:
- what changed
- key decisions
- verification performed
- next steps / follow-ups

## Pre-Commit Checklist

- [ ] Read the relevant docs/specs first
- [ ] Task PRD matches the implementation
- [ ] Touched C++ files formatted with `clang-format`
- [ ] Project builds for the affected scope
- [ ] Tests run when applicable
- [ ] No debug-only logging accidentally left behind
- [ ] Docs updated if behavior or workflow changed
- [ ] `.trellis/.current-task` cleared or intentionally left active

## Quick Reference

| Command | Purpose |
|---|---|
| `./.trellis/scripts/start-session.sh` | Start Trellis session context and remind what to read |
| `./.trellis/scripts/get-context.sh` | Show branch, task, active tasks, key paths |
| `./.trellis/scripts/task.sh create` | Create a new task directory |
| `./.trellis/scripts/task.sh init-context` | Seed task context JSONL files |
| `./.trellis/scripts/task.sh start` | Mark task active |
| `./.trellis/scripts/task.sh finish` | Mark current task done |
| `./.trellis/scripts/task.sh list` | List active tasks |

## Best Practices

- Use `frontend` specs for Qt widget work and settings pages.
- Use `backend` specs for providers/controllers/network/settings work.
- Add more spec files as repeated patterns emerge.
- Keep PRDs concrete; vague tasks create vague code.
- Prefer repo-relative task paths in journals and notes.
