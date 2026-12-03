# Licensing of fltk-dock

Decision date: 2026-12-03. Approved by the project owner, Hans Dijkema.

Original project code is licensed under **LGPL-2.0-only WITH FLTK-exception**. The project
explicitly grants the exception for its own library, rather than relying on the
fact that it links to FLTK. The exception covers its stated subclassing/static
linking cases; modifications to the covered library remain subject to the full
license terms. The root LICENSE includes the complete upstream FLTK 1.4.5 COPYING
text unchanged after the project-specific grant. Existing notices are retained.

The SPDX exception is specified for LGPL-2.0-only:
[FLTK exception](https://spdx.org/licenses/FLTK-exception.html).
The upstream terms are [FLTK COPYING](https://www.fltk.org/COPYING.php).
This supersedes earlier project-level LGPL 2.1/LGPL 3 proposals and source grants
for newly distributed original project code. Published historical tags are not
rewritten. The new grant does not change independent third-party licenses.

Dependency source, fonts, data, icons and separately retained license texts keep
their original terms. In particular, a library-level exception does not waive the
obligations of a separately linked dependency. Application code and the independent
Turjan engine are outside this repository's license change. Installed packages
already copy the root LICENSE; redistribution must use the matching current text.

## Verification

Check consistent root/readme/SPDX declarations and retain byte-identical third-
party notices. Source-header changes contain no behavioral modification. Native
runtime tests are needed only for code changes made alongside this licensing task.
