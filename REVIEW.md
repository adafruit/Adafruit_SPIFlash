# Review policy

pr-review reads this file from the PR's base branch, never the PR's own copy.

## Dimensions

- correctness: logic, error and edge paths, address, length and sector bounds, cache state, resource lifetime
- concurrency: interrupt and thread safety, shared state, ordering, reentrancy
- hardware conformance: flash commands, device capabilities and transport register use against the flash device's
  datasheet and the MCU reference manual and errata through the read-doc skill
- API, compatibility and conventions: public API and configuration, backward compatibility, tests and docs kept in
  step, the repository's own conventions, clang-format v15 on C/C++ outside `examples/SdFat_format` and `tools`
  included

## What counts as a defect

- An internal-flash transport (RP2040, ESP32) reaching outside the window its core reserves, or an address picked
  here in place of that window. The CircuitPython window (`Adafruit_FlashTransport_RP2040::CPY_START_ADDR`,
  `CPY_SIZE`) as it is defined now is the exception to both; a change to either value is not.
- A change to one example's `flash_config.h` not copied to every other example's (`tools/update-flash_config.py`).
- A public API change that leaves an example or a transport stale.
- A library a core bundles, so CI stays green, used without its `library.properties` `depends=` entry.
- A HIL sketch that lets a malformed, misaligned or out-of-window request reach an erase or write.
- A new or substantially changed `.claude/` script without its test in `.claude/test/`.
- A contract page left saying something its script no longer does.
- Not a defect, but always reported: a `test/hil/*.json` change that moves or widens a test region or adds a board's
  storage, for the maintainer's board-specific decision.

## Evidence

Every finding names `file:line` and a concrete trigger, the inputs or state that reach it, with its consequence.
A hardware claim cites the document and section read through `read-doc`; a lookup that could not run is pending.
A finding with no reproducible path, or a hardware claim no document confirms, is reported as a question, not a
defect.

## Leave to CI

Do not repeat what CI and pre-commit already report (example build failures, `.claude/` script test failures, formatting
and spelling); a cause you verified independently is still a finding. Report what they cannot see: a build failure in
the HIL sketches (`test/hil/`, outside `examples/`); what a sketch does on a flash chip, since CI runs no HIL (transport
behaviour, window and region bounds at run time); and cores and boards outside CI's build matrix.

## Limits

- nits: 5
