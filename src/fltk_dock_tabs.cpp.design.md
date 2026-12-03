# Native tab geometry, painting and input

The wrapper reuses Fl_Tabs selection/keyboard/overflow, reserves extra label padding
and paints flat rectangular tabs with consistent close hit boxes. Dock Panel drags
call Host preview/finish_drag; ordinary pages remain native.

Content pushes/drags/releases route directly through Fl_Group with per-instance
state. FLTK 1.4 uses function-static tab forwarding/drag variables shared by nested
Fl_Tabs, which can misroute child input. Wheel events on a fully fitting tab strip
are consumed with zero offset. Native overflow calculations otherwise continue;
positive offsets are clamped after delegation. This avoids FLTK's right shift for
a wheel event when content is narrower than its strip.

The native contract fixture toggles a real checkbox repeatedly through nested tabs
and dispatches wheel events with zero/positive/negative horizontal deltas. No OS
input is injected; docking/ownership scenarios remain in the same suite.

## Single-click gestures, 0.2.3

Every FL_PUSH resets content_press_ from that press's hit area. Native child
widgets can receive their release directly from FLTK, bypassing tab ancestors;
those ancestors must not carry their content flag into a later tab-label gesture.
The correction retains native selection, close buttons, keyboard and overflow,
with the existing dock drag handling. The nested native fixture fails before the
fix and passes after it, alternating field/checkbox input and document/output tabs.

## Page-edge painting, 0.3.0

Native Fl_Tabs adds a five-pixel selection strip and clips the top of the selected
page when selection_color differs from the page background. Our rectangular tab
already has an accent. draw saves the requested tab color, temporarily matches the
native selection color to the selected page, then calls the native painter and
restores it. draw_tab uses the saved color. The redundant strip and its clipping
are suppressed without moving the page or changing the requested tab fill.
