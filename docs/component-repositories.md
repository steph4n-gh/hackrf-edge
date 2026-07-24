# Component repositories

HackRF Edge is an umbrella project. The public hub describes how exact
component versions combine; it does not replace their source history or
licenses.

## Publication map

| Component | Release role | Upstream | Current Edge publication status |
| --- | --- | --- | --- |
| Public umbrella | Required | [steph4n-gh/hackrf-edge](https://github.com/steph4n-gh/hackrf-edge) | Published release authority and documentation |
| HackRF firmware and `libhackrf` | Required | [portapack-mayhem/hackrf](https://github.com/portapack-mayhem/hackrf) | [Edge fork](https://github.com/steph4n-gh/hackrf-edge-firmware) at `13ea6518c6d3348c682b11ffcd0abe3482abf855` |
| PortaPack Mayhem | Required | [portapack-mayhem/mayhem-firmware](https://github.com/portapack-mayhem/mayhem-firmware) | [Edge fork](https://github.com/steph4n-gh/mayhem-edge-firmware) at `ef349833d3bb496477809478fa218ed4697e809e` |
| SoapyHackRF | Optional | [pothosware/SoapyHackRF](https://github.com/pothosware/SoapyHackRF) | Edge integration publication pending |
| SatTime | Optional | Project-specific source | Public repository and exact integration pin pending |

The release map is
[`v0.1.0-alpha.1.json`](../manifests/v0.1.0-alpha.1.json). The earlier
[`prxq0016` candidate manifest](../manifests/prxq0016-candidate.json) remains
an immutable metadata-only qualification boundary; it does not itself
authorize distribution.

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
