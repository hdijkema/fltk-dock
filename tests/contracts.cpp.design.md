# tests/contracts.cpp design

Synthetic native Host/Panel/Tabs scenarios own all data, windows and event injection. New cases verify silent resize registration/identical bounds, content geometry established before hook, and clearing the hook. Existing drag/float/redock/tab/owner-hide and image artifacts remain. Explicit output directory is test-owned; no user documents/preferences/clipboard are accessed.

## Child-only damage, 0.2.1

A native child-only label/redraw capture must byte-match a forced full window repaint. This catches accidental whole-panel erase independently of Typelior, before existing drag/tab/float/window-close scenarios.

Version 0.2.2 also qualifies nested native checkbox input and non-overflow wheel
clamping. Static consumers must rebuild with matching headers; public signatures
and FLTK ownership/selection contracts remain unchanged.

Version 0.2.3 reproduces the formerly lost first click: a checkbox or input gets
its own release, then one press/release pair must activate the next nested or
outer document tab. Four alternations verify the fix is per gesture, not a
one-time focus workaround. The case fails on 0.2.2 and passes with the correction.

A rendered three-pixel page-edge marker must remain visible after switching
between differently colored pages and resizing. The requested white tab color
and page position must survive each draw. tab-page-edge.png records the fixture.
The same test runs from the installed SDK; windows/data are synthetic.
