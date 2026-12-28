# Module Source Naming

Align Rack source files and C++ identifiers with the display names introduced
by specs 011 and 012. Preserve existing patches and hardware terminology.

Created: 2026-12-28

Status: COMPLETE

## Requirements And Examples

-   Give each of the 17 models a top-level source file named after its
    display name with spaces and hyphens removed. Preserve acronym case.
-   Use the same stem for the processor, widget and model. For example,
    Voice 2612 uses `Voice2612.cpp`, `Voice2612`, `Voice2612Widget` and
    `modelVoice2612`. Loading slug `2612` must still select that voice.
-   Split the two blanks into `Contour2612.cpp` and `SiliconSSMP.cpp`.
    Keep Rack's empty Module and both themed panels with four screws.
-   Update registration, tests, capture helpers, the C++ guide and current
    plans. Preserve registration order and literal slugs.

## Non-Goals

Leave DSP, Rack IDs, JSON, metadata, artwork, presets, patches, manuals and
historical records unchanged. No release or new modules are planned here.

## Acceptance And Validation

Compare all file stems and registrations with the manifest and the prior
registration order. Check current source links and review the diff for
changed literals. Require a successful plugin build, DSP and Rack suites,
capture tests and both capture executables.

From the repository root with the prepared parent Rack tree and prerequisites
in CONTRIBUTING.md, use a graphical desktop and Python with Pillow.

```shell
make -j4 test RACK_DIR=/nonexistent-sdk
make -j4 all test-rack
make -C tools/capture -j4 .build/capture .build/adsr_scope
make -C tools/capture capture test test-native
git diff --cached --check
```

## Completion Evidence

On 2026-12-28, the macOS plugin build, 13 DSP suites, 8 headless Rack
suites and both capture executables passed. The system Python lacked
Pillow on the first attempt. Setting the capture Makefile's `PYTHON` to
a Python 3.12 interpreter with Pillow allowed the full native batch,
export tests and native failure checks to pass. The compiler reported
libc++ deployment target and deprecated Rack API warnings.

Compared with `719e6eb9`, all 17 stems match the manifest and all slugs
remain in registration order. After applying the identifier mapping and
ignoring line comments, the 15 sound module sources matched the originals.
Both blank widgets use their original SVGs and share four screw positions
in `src/widget/blank.hpp`. Source links and the staged diff were checked.

Validation was local to macOS. No manual listening or interactive patch
reload was performed.
