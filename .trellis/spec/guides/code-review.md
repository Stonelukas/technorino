# Code Review Checklist

Use this guide during `check` / final review.

## Scope fit

- The implementation matches the PRD and acceptance criteria.
- The change is limited to the necessary files.
- No unrelated cleanup or opportunistic refactor slipped in.

## Project conventions

- Naming matches `docs/code-standards.md`.
- Touched C++ files were formatted with `clang-format`.
- Header/source pairing and include style match nearby code.

## Architecture

- UI logic stays in widget/page code.
- Core logic stays in providers/controllers/common/singletons.
- Existing signal/data-flow patterns are respected.
- Settings changes integrate with the current persistence/update model.

## Quality

- No obvious null/ownership/lifetime hazards introduced.
- Error paths are handled sensibly.
- User-facing text and setting labels are coherent.
- No debug-only logging or temporary code left behind.

## Verification

- The project builds for the affected scope.
- Tests ran when behavior changed or tests were added.
- Any manual verification steps are recorded in the journal or task notes.
