# tests/contracts.cpp design

Synthetic native Host/Panel/Tabs scenarios own all data, windows and event injection. New cases verify silent resize registration/identical bounds, content geometry established before hook, and clearing the hook. Existing drag/float/redock/tab/owner-hide and image artifacts remain. Explicit output directory is test-owned; no user documents/preferences/clipboard are accessed.
