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
