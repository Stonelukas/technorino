# Widgets and UI Patterns

## Scope

Use for work in `src/widgets/`, settings pages, dialogs, notebook/split UI, and related interaction flows.

## Expectations

- Follow existing Qt widget composition patterns before inventing new ones.
- Prefer extending nearby widget/page behavior over introducing new abstractions.
- Keep signal/slot flow easy to trace.
- Match existing naming conventions from `docs/code-standards.md`.

## Read before editing

- `docs/system-architecture.md` — notebook/split/component relationships
- `docs/codebase-summary.md` — widget directory map
- the nearest existing `.hpp` / `.cpp` pair for the component you touch

## Common patterns

### Settings-driven UI

- settings live in `src/singletons/Settings.*`
- UI should react to setting changes through the existing setting/signal pattern
- choose names that fit the established settings naming scheme

### Split / notebook work

Touch the smallest surface possible:

- notebook/tab behavior → `src/widgets/Notebook*`
- split layout or interactions → `src/widgets/splits/*`
- settings UI → `src/widgets/settingspages/*`
- reusable controls → `src/widgets/buttons/*`, `helper/*`, `listview/*`

### Integrated sidebar expectations

- The sidebar is not a popup workaround anymore; it is a dedicated `WindowType::Sidebar` window with its own notebook state.
- UI/Notebook changes must preserve the distinction between main-window tabs and sidebar tabs.
- Reopening the sidebar after closing only that window must restore its existing tabs instead of starting from a blank notebook.

## Review checklist

- Does the change fit the surrounding widget patterns?
- Are signal connections clear and ownership-safe?
- Is the behavior reflected in settings/UI text where needed?
- Did you avoid unrelated visual churn?
- Were touched files formatted with `clang-format`?
