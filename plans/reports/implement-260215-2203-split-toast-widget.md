# Implementation Report: Phase 3 - SplitToast UI Widget

## Implementation Complete

### Files Created

- `/home/stonelukas/Dev/technorino/src/widgets/splits/SplitToast.hpp` - SplitToast widget header
- `/home/stonelukas/Dev/technorino/src/widgets/splits/SplitToast.cpp` - SplitToast widget implementation

### Files Modified

- `/home/stonelukas/Dev/technorino/src/widgets/splits/Split.hpp` - Added `SplitToast` forward declaration and `toast_` member
- `/home/stonelukas/Dev/technorino/src/widgets/splits/Split.cpp` - Added include, constructor init, hide, signal connection, resize positioning
- `/home/stonelukas/Dev/technorino/src/CMakeLists.txt` - Added SplitToast.cpp/.hpp to build

### Implementation Summary

1. **SplitToast widget** (`SplitToast.hpp` / `SplitToast.cpp`):
   - Inherits from `BaseWidget`, created as a child of `Split` (same pattern as `SplitOverlay`)
   - Horizontal layout: pinner label (bold), message label (expanding, plain text), countdown label (fixed 40px), close button (SvgButton with cancel.svg)
   - `showPinnedChat()` displays pinner name, message, starts countdown timer if `endsAt` is set
   - `clearPinnedChat()` stops timer and hides
   - `updateEndsAt()` updates countdown target without full re-show
   - `updateCountdown()` calculates remaining time from epoch seconds, formats as `M:SS`, auto-clears when expired
   - `paintEvent()` fills background with `splits.header.background`, draws 1px accent border at bottom
   - `scaleChangedEvent()` updates font sizes and text colors from theme

2. **Close button**: Uses `SvgButton` with `:/buttons/cancel.svg` (dark) / `:/buttons/cancelDark.svg` (light) -- same pattern as `SplitInput`'s reply cancel button. The original plan used raw `Button` which is abstract; adapted to use `SvgButton` which is the correct concrete subclass.

3. **Split integration**:
   - `toast_` initialized in constructor initializer list after `overlay_`, hidden by default
   - In `setChannel()`: connects `TwitchChannel::pinnedChatChanged` signal via `channelSignalHolder_`; also checks current pin state immediately for channels that already have a pin
   - Non-Twitch channels clear the toast
   - In `resizeEvent()`: positions toast below header at `(0, header_->height())` with full width and preferred height

### Design Decisions

- Used `SvgButton` instead of raw `Button` (which is abstract with pure virtual `paintContent()`). Matched the cancel button pattern from `SplitInput::SplitInput()`.
- `endsAt_` stored as `std::optional<int>` (epoch seconds) matching `TwitchChannel::PinnedChat::endsAt`.
- Toast positioned manually in `resizeEvent` (not in layout), following the `SplitOverlay` pattern exactly.

### Verification Results

- Build not attempted (as instructed by task spec: "Do NOT attempt to build")
- Code compiles conceptually: all includes present, types match, API usage matches existing patterns
- Style matches codebase: 4-space indent, `this->` prefix, Allman brace style, SPDX headers

### Unresolved Questions

- Text truncation: `QLabel` with `QSizePolicy::Expanding` inside `QHBoxLayout` will naturally clip long messages, but does not show an ellipsis. A follow-up could add `setTextElideMode(Qt::ElideRight)` if needed (deferred to Phase 4 polish).
