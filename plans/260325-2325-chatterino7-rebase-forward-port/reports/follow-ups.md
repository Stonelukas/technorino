# Follow-ups after first-pass Chatterino7 forward-port

_Date:_ 2026-03-26

## Major remaining feature groups

### 1. Technorino settings tab
Still missing as a first-class settings surface. This likely aggregates several Technorino-only toggles and shortcuts to existing behavior.

### 2. Usercard enhancements
Still missing as a coherent feature group, including extended user info and usercard workflow improvements that existed in old Technorino.

## Recommended execution order

1. Technorino settings tab
2. Usercard enhancements
3. Runtime verification sweep across already-ported features
4. Smaller remaining UX / polish deltas discovered during verification

## Rationale

- The original migration branch now has enough core runtime behavior restored that large remaining gaps should be planned as focused feature groups.
- The settings tab is a lower-risk entry point that may also reveal or centralize additional still-missing toggles.
- The usercard work is broader and likely touches API, layout, and interaction logic, so it benefits from a dedicated plan.

## Explicitly deferred from first-pass closeout

- full Technorino settings tab
- full usercard enhancement set
- any smaller residual polish not yet re-audited after the latest forward-port commits
- runtime smoke validation of all newly ported features
