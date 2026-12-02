# ADR-002: Native tab content and wheel handling

Status: accepted, 2026-12-02.

FLTK 1.4 shares tab forwarding/drag variables between Fl_Tabs instances and can
produce a positive wheel offset for a fully fitting tab strip. Penthario nests
query and result tabs, so native body input and strip stability matter directly.

## Make or Reuse Open Source decision

Extend the existing Fl_Tabs adapter at the affected event boundary. Content presses
use per-instance state and native Fl_Group dispatch. Fitting strips keep offset
zero; actual overflow, selection, keyboard behavior and dock Panel drags continue
to use FLTK/Host. Do not fork the complete upstream tab widget or build a second
selection/child ownership model. No dependency or license change is introduced.

The private state changes object size: rebuild static consumers with matching 0.2.2
headers/library. Native source and installed-consumer contracts qualify nested real
checkbox input, wheel deltas and existing dock lifetimes. Windows is the tested
platform; physical-input/accessibility and other platforms remain separate gates.
