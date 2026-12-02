# include/fltk_dock.h design

Public GUI-thread Host/Panel ownership and dock/float/tab/open/snapshot API. Host adopts heap content and owns floating windows. Panel::resize_callback stores an optional silent hook, invoked after new content bounds. The hook must not destroy/reparent panels or reenter docking; clear it before the borrowed receiver dies. Version 0.2 changes private native class layout, so rebuild consumers.
