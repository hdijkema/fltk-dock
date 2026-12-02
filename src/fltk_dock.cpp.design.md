# src/fltk_dock.cpp design

Host owns edge placement, splitters, native floating windows and animated docking feedback around its center. Panel::resize applies frame bounds, content inset/title geometry, then notifies only for changed bounds. Registration/identical bounds/cleared hooks are silent. No document model, CSS or persistence policy enters the library. Source contracts exercise real float/redock/tab/hide/owner-close as well as callback order; installed consumer checks exported callback use.
