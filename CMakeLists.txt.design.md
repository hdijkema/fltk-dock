# CMakeLists.txt design

Build/export the existing C++17 static fltk-dock target against FLTK 1.4.5, optional examples/native tests and installed consumer discovery. Version 0.2 records the narrow panel resize hook. Installed FLTK can be required with FLTK_DOCK_FETCH_FLTK=OFF; Typelior uses that mode. Package config exports public includes/targets; no document dependency is added.
