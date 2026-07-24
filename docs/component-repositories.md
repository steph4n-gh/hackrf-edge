# Component repositories

HackRF Edge is an umbrella project. The public hub describes how exact
component versions combine; it does not replace their source history or
licenses.

## Publication map

| Component | Release role | Upstream | Current Edge publication status |
| --- | --- | --- | --- |
| Public umbrella | Required | [steph4n-gh/hackrf-edge](https://github.com/steph4n-gh/hackrf-edge) | Published metadata and documentation |
| HackRF firmware and `libhackrf` | Required | [greatscottgadgets/hackrf](https://github.com/greatscottgadgets/hackrf) | Edge fork/commit publication pending |
| PortaPack Mayhem | Required | [portapack-mayhem/mayhem-firmware](https://github.com/portapack-mayhem/mayhem-firmware) | Edge fork/commit publication pending |
| SoapyHackRF | Optional | [pothosware/SoapyHackRF](https://github.com/pothosware/SoapyHackRF) | Edge integration publication pending |
| SatTime | Optional | Project-specific source | Public repository and exact integration pin pending |

The absence of an Edge repository link is intentional. The project will not
publish a guessed URL or describe a private commit as publicly reproducible.
The current machine-readable map is the
[`prxq0016` metadata-only candidate manifest](../manifests/prxq0016-candidate.json).

## When a component becomes public-release material

A component is part of a HackRF Edge release only when the release manifest
contains:

- its canonical public repository URL;
- an exact commit identifier;
- upstream relationship and modification boundary;
- applicable license information;
- reproducible build inputs;
- the hashes of derived release artifacts; and
- a status that explicitly authorizes distribution.

Required components must be published and pinned before release. Optional
components may remain explicitly pending and are then outside that release;
if included, they must satisfy the same public URL, exact-commit, license, and
artifact rules as required components.

A branch name such as `main`, a moving tag, or a documentation reference is
not an exact release pin.

## Source-history policy

Firmware forks should begin from clean upstream history and carry Edge changes
as reviewable commits. Private laboratory evidence, generated binaries,
captures, and machine-specific files do not belong in those histories.

The public umbrella may link to a private engineering record in prose, but no
public build or license claim may depend on inaccessible source.

## Upstream orientation

Changes should be separated into:

- generally useful fixes suitable for upstream submission;
- Edge protocol or product behavior that belongs in a maintained fork; and
- private qualification evidence that remains outside source repositories.

This separation keeps upstream review practical while allowing exact product
manifests.
