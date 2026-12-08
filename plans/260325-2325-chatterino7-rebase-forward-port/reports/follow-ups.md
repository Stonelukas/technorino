# Follow-ups after first-pass Chatterino7 forward-port

_Date:_ 2026-03-26

## Major remaining feature groups

### 1. Technorino settings tab
Still missing as a first-class settings surface. This likely aggregates several Technorino-only toggles and shortcuts to existing behavior.

### 2. Usercard enhancements
Still missing as a coherent feature group, including extended user info and usercard workflow improvements that existed in old Technorino.

## Validated execution order

1. Usercard enhancements
2. Technorino settings tab
3. Runtime verification sweep across already-ported features
4. Smaller remaining UX / polish deltas discovered during verification

## Validation notes

- The original migration branch now has enough core runtime behavior restored that large remaining gaps should be planned as focused feature groups.
- The validated order is to execute usercard enhancements first, then the Technorino settings tab.
- Both follow-up plans were validated with a stronger parity target: restore the full old feature set where feasible, while still preferring current upstream UX when Technorino behavior is not clearly better.
- Completion for each follow-up plan requires build success plus a targeted manual smoke test.

## Explicitly deferred from first-pass closeout

- full Technorino settings tab
- full usercard enhancement set
- any smaller residual polish not yet re-audited after the latest forward-port commits
- runtime smoke validation of all newly ported features
