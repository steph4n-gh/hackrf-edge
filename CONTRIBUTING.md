# Contributing to HackRF Edge

HackRF Edge is an experimental, upstream-oriented receiver project. Useful
contributions preserve stock compatibility, fail-closed evidence handling,
recovery, and narrowly stated hardware claims.

## Current public scope

This repository is a release-authority, protocol, reference, and
qualification hub. Firmware assets belong in an authorized GitHub Release,
not in the Git tree. A pull request must not introduce device-specific
evidence or an unpinned dependency on a private repository.

Good first contributions include:

- clarifying a protocol without changing its wire meaning;
- adding malformed-input and ABI-layout tests;
- improving portable installation or recovery documentation;
- reporting a sanitized hardware result;
- improving public-tree privacy and license checks; and
- preparing an upstreamable change in the appropriate component repository.

## Before opening an issue

Search existing Issues and Discussions. For a hardware report, record:

- candidate/build identity and artifact checksum;
- HackRF board revision and RF front-end family;
- PortaPack model, if attached;
- SD-card model, capacity, filesystem, and allocation-unit size when relevant;
- exact steps and terminal result; and
- whether recovery was required.

Do not publish USB serials, volume UUIDs, personal paths, raw captures,
credentials, or private qualification evidence. Report vulnerabilities
through the private process in [SECURITY.md](SECURITY.md).

## Pull requests

Keep changes focused and explain:

1. the problem and the compatibility boundary;
2. the observable behavior before and after;
3. tests or evidence supporting the change;
4. hardware, RF, USB, filesystem, or recovery impact;
5. whether a public product claim changes; and
6. all applicable source and license boundaries.

A wire-format change must update the normative specification, reference
layout, strict decoder behavior, malformed-input tests, and versioning
together. Never weaken a loss, identity, filesystem, or recovery check merely
to make a test pass.

Public CI is source-only. Hardware writes and HIL require a separate reviewed
procedure, an explicit target, and a verified recovery path. Contributors are
never expected to flash hardware for a documentation-only change.

## Hardware evidence

Hardware evidence must distinguish:

- a community observation;
- a repeated result;
- a project-reviewed qualification; and
- a broadly supported configuration.

One successful device does not establish broad support. Include failures and
partial outcomes; they are often more informative than a silently filtered
success.

## Licensing

Unless a file says otherwise, contributions to original umbrella material are
accepted under `MIT OR Apache-2.0`. By submitting a contribution, you confirm
that you have the right to provide it under those terms.

Changes to HackRF, Mayhem, libhackrf, SoapyHackRF, SatTime, or another
component retain that component's license and contribution rules. Preserve
SPDX identifiers, copyright notices, modification notices, and upstream
attribution.
