# Native rectangular tabs

Tabs extends Fl_Tabs. Children and keyboard/page selection remain native; optional
Panel drags route to the owning Host. Drawing/hit_close share padded tab bounds.
resize reserves a 30px strip and resets horizontal offset before fitting pages.

content_press_ is per-instance native content input state. It avoids FLTK 1.4's
shared function-static tab forwarding across nested tab widgets. A fully fitting
strip does not scroll horizontally; an overflowing strip retains native pull-down
behavior. New private state requires rebuilding static-library consumers together
with the 0.2.2 header. GUI-thread only, children owned by native Fl_Tabs.

Version 0.2.3 resets content routing for each new press, because a native child's
release need not visit the tab ancestor. Public API and member layout are unchanged;
selection/close/overflow remain native. Static consumers need the updated library.

Version 0.3.0 adds a draw override and private saved active-tab color. Rebuild
static consumers with matching headers. The requested selection color is restored
after drawing; public geometry, input and ownership contracts remain unchanged.
