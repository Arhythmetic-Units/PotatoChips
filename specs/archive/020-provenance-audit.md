# 020 Licensing Provenance Audit

Created: 2026-12-28

Status: COMPLETE

## Goal

Determine which permissions can be documented for the YM2612 implementation,
imported figures and Echo presets. Make remaining uncertainty visible to
maintainers and distributors in the [inventory](../../docs/licenses/THIRD-PARTY.txt)
and [licensing guide](../../LICENSING.md). Build on the
[original inventory](001-licensing-and-project-documentation.md).

## Examples

-   An upstream GPL header added after a fork is a lead. Record the exact
    code and evidence connecting the grant to the retained implementation
    before changing the historical warning.
-   A manual citation may explain an envelope without identifying who drew
    its illustration. Track the image and the underlying facts separately.
-   Two presets can use the same filter values under different names. Group
    identical settings for comparison and retain both paths in the record.

## Requirements

1.  Trace the Game_Music_Emu import at `8131f7dc` through the four headers
    in `src/dsp/yamaha_ym2612/`. Compare retained code and tables with
    dated upstream revisions, notices and relicensing evidence. Check
    the separate TercerBrazo import at `a36d8867` and its descendants in
    Voice 2612 and Operator 2612. Identify which modules use each portion.
    Preserve the [historical notice](../../docs/licenses/MAME-HISTORICAL.txt).
2.  Trace all eight SVGs in `res/BossFight_algorithms/` and both
    `manual/{BossFight,MiniBoss}/img/envelope.png` images. Check import
    history, metadata, credits and original publications. Distinguish
    runtime assets from figures distributed in manuals and source.
3.  Inventory every `presets/SuperEcho/*.vcvm` file (60 at planning).
    Compare saved FIR settings, import history and available source
    records. Separate author-created settings, transcriptions and
    unknowns. Preserve filenames, values and attribution.
4.  For each item or documented group, record paths, author if known,
    import commit, upstream URL and revision or publication, applicable
    notice, local changes and distribution context. Cite primary evidence
    for each conclusion. Mark missing evidence explicitly. Keep private
    correspondence out of tracked files.
5.  Distinguish documented permissions, conflicting terms and unknowns.
    Evaluate source, binary, manual and preset redistribution separately
    from musical output. For each open issue recommend a next step such
    as obtaining permission, legal review or an independently created
    replacement. Record findings in the inventory and summarize material
    limitations in the guide.

## Non-Goals

Do not relicense material, remove historical notices, contact third parties,
replace code or assets, change patch compatibility, or publish a release.
Plan any remediation separately. The [optional engine](../010-nuked-opn2-engines.md)
does not settle the provenance of the existing implementation.

## Acceptance Criteria

- [x] Every scoped path maps to a finding with evidence or a specific gap.
- [x] The YM2612 record addresses both import histories and explains whether
      later grants cover the retained portions.
- [x] All ten figures and every Echo preset are accounted for, including any
      additions or removals since planning.
- [x] The guide and inventory agree on permissions and unresolved risks.
      Each open issue has a follow-up recommendation.
- [x] Record the audited commit, dates, commands, results, manual evidence
      review and limitations here. Completion means all items were assessed.
      It does not imply every right was established.

## Validation

Run from the repository root with full Git history, Python 3 and the
vendored dependencies. Compare the resulting paths and import notices
against the inventory. Inspect upstream evidence manually.

```shell
git rev-parse HEAD
git show 8131f7dc:src/dsp/Ym2612_Emu.cpp | head -80
git show --stat a36d8867
git ls-files src/dsp/yamaha_ym2612 res/BossFight_algorithms \
    manual/BossFight/img/envelope.png manual/MiniBoss/img/envelope.png \
    'presets/SuperEcho/*.vcvm'
git log --oneline --name-status --find-renames -- src/dsp/yamaha_ym2612 \
    src/Voice2612.cpp src/Operator2612.cpp res/BossFight_algorithms \
    manual/BossFight/img/envelope.png manual/MiniBoss/img/envelope.png presets/SuperEcho
python3 scripts/validate.py dependencies
git diff --check HEAD
```

For packaged notice changes, use a clean build workspace with Rack set up
per [CONTRIBUTING.md](../../CONTRIBUTING.md#prepare-a-release), Make and
Zstandard. Start with no previous archives in `dist/`.

```shell
make -j2 dist
python3 scripts/validate.py package dist/*.vcvplugin
```

## Completion Evidence

Reviewed 2026-12-29 UTC at
`8b5eb40d2a01aedd1d88111d2f79dc87dc499449` with full Git history.
The [inventory](../../docs/licenses/THIRD-PARTY.txt) records the primary
URLs, revisions, notices, distribution contexts and follow-up actions.
The [guide](../../LICENSING.md) summarizes the remaining risks. The
audit establishes provenance to the extent supported by public evidence.
It grants no rights and makes no release decision.

### Evidence Review

Ran the history and inventory commands above, plus `git log --follow`
on the module, image and preset paths. Inspected the original files with
`git show`, the upstream archives and repositories, SnesLab revision
history and the Sega manual's "Envelope Specification". The four headers,
ten figures and 60 presets were unchanged since planning at `1d2cbc7c`.
Also reviewed both module sources and the shared display's history.

-   Compared both imported files with the matching ZIP members using
    `cmp` and `shasum -a 256`. The original notice matched the bundled
    text after stripping the comment delimiters. Compared attack and
    routing code manually. Parsed numeric initializers after removing
    comments and checked 728 entries per implementation across four
    revisions. All matched. The scope of later GPL grants for the
    original fork remains unresolved.
-   Compared all eight original algorithm files with TercerBrazo 1.0.3,
    inspected the later exports and checked PNG chunks and file bytes.
    The original SVGs matched upstream. Both PNGs matched the same
    imported file. Artist attribution and reproduction rights remain open.
-   Used Python 3 to compare the game and tap columns from SnesLab
    revision 945 with both versions of the notebook at `7f5557e8` and
    `d04a16c9`. Converted each byte to signed form, substituted zero for
    `$XX` and keyed rows by the notebook's class and filename rules.
    The 70 rows yielded 59 paths after 11 repeated writes. Every last
    value matched IDs 4 through 11 in the corresponding preset. Verified
    the local default separately. All 60 vectors were distinct and
    unchanged from `7f5557e8`. Historical table terms and rights in the
    underlying game settings still need review.

### Validation Results

`python3 scripts/validate.py dependencies` and `git diff --check HEAD`
passed. Built in a fresh `git archive 8b5eb40d` export with the revised
guide and inventory, setting `RACK_DIR` to the local Rack tree.
`make -j2 dist` and `python3 scripts/validate.py package dist/*.vcvplugin`
passed for macOS arm64, version 2.1.1. This isolated the audit from
concurrent edits and existing archives. No other platform was built.
No code, preset, illustration or historical notice was changed by this
audit. No third parties were contacted.
