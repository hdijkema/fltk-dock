# CMakeLists.txt design

Build/export the existing C++17 static fltk-dock target against FLTK 1.4.5, optional examples/native tests and installed consumer discovery. Version 0.2 records the narrow panel resize hook. Installed FLTK can be required with FLTK_DOCK_FETCH_FLTK=OFF; Typelior uses that mode. Package config exports public includes/targets; no document dependency is added.

## Child-only damage, 0.2.1

SDK 0.2.1 records the backward-compatible native paint correction. Typelior installed discovery requires that patch to avoid loading the previous partial-damage bug.

Version 0.2.2 also qualifies nested native checkbox input and non-overflow wheel
clamping. Static consumers must rebuild with matching headers; public signatures
and FLTK ownership/selection contracts remain unchanged.

Version 0.2.3 qualifies single-click selection after native nested child input.
The installed package consumer requires that patch and runs the same native
contract suite, including docking/drag/close and wheel regression scenarios.

Version 0.3.0 records the Tabs private-layout addition. The installed consumer
requires matching headers/library and repeats the native page-edge regression.
