# ADR-001: Content resize notification

Date: 2026-12-02. Status: implemented in 0.2.0.

Typelior needs to lay out composed native style rows after docking/float bounds
change. Make or Reuse Open Source: extend this existing independent FLTK library
with Panel::resize_callback instead of a host-specific panel subclass or polling.

The optional stored callback runs on the GUI thread after content geometry is
final, only for changed bounds. Registration/clearing is silent. A hook may update
its content but must not destroy/reparent panels or reenter docking. The caller
clears borrowed callbacks before receiver destruction. No application/style model
or event framework enters the component. Rebuild static consumers for its private
class-size change. Native source and installed consumers qualify the contract.
