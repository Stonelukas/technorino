# Add usercard button to highlight a user

## Goal
Allow adding the currently viewed user to highlighted users directly from the usercard.

## Requirements
- Add a button in the usercard action row for highlighting the current user.
- Clicking the button should add an exact user highlight rule to `highlightedUsers`.
- Use the same default values as the Highlighting settings page for new user highlight entries.
- Avoid creating duplicate highlight entries.
- Reflect current state in the usercard when the user is already highlighted.
- Hide the button for the current user, consistent with block/ignore controls.

## Acceptance Criteria
- [ ] A highlight button is visible in the usercard for other users.
- [ ] Clicking it adds an exact highlighted-user rule for that username.
- [ ] Reopening or updating the usercard shows that already-highlighted users are already covered.
- [ ] Duplicate exact rules are not appended.
- [ ] The implementation reuses existing highlight settings/storage instead of introducing a new path.

## Technical Notes
- Primary UI integration point: `src/widgets/dialogs/UserInfoPopup.*`
- Use `getSettings()->highlightedUsers`
- Match defaults used in `src/widgets/settingspages/HighlightingPage.cpp`

## Risks / Edge Cases
- Usercards opened by ID may not have a username immediately.
- Existing regex-based highlight rules may already cover the user.
