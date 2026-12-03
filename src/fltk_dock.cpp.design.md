# src/fltk_dock.cpp design

Host owns edge placement, splitters, native floating windows and animated docking feedback around its center. Panel::resize applies frame bounds, content inset/title geometry, then notifies only for changed bounds. Registration/identical bounds/cleared hooks are silent. No document model, CSS or persistence policy enters the library. Source contracts exercise real float/redock/tab/hide/owner-close as well as callback order; installed consumer checks exported callback use.

## Child-only damage, 0.2.1

Panel::draw paints the frame/title only for FL_DAMAGE_ALL and then lets native draw_children honor partial child damage. Unconditionally clearing the panel background erased unaffected table cells while only the damaged row repainted. Native strict partial/full capture regression protects this generic fix, also exercised through installed Typelior.

The docked float control now draws two complete overlapping window outlines,
with the foreground filled before its border. Floating panels retain the single
outline return-to-dock control. Hit regions, drag logic and actions are unchanged.
