# Third-party software and licensing

HackRF Edge is an umbrella around separately licensed projects. Ownership of
project-specific changes does not remove upstream obligations.

| Component | Principal license boundary |
| --- | --- |
| HackRF firmware and tools | GPL-2.0 material; consult the exact source tree |
| `libhackrf` | BSD-3-Clause |
| PortaPack Mayhem | Mixed GPL, Apache, and file-level terms |
| `libopencm3` | LGPL/GPL material under its included notices |
| `libusb` | LGPL-2.1-or-later |
| SoapyHackRF | MIT |
| SatTime and dependencies | Terms in the exact source tree |
| `CODE_OF_CONDUCT.md` adaptation | CC-BY-4.0 |
| Original public HackRF Edge umbrella material | MIT OR Apache-2.0 unless marked otherwise |

This table is a navigation aid, not a substitute for the applicable source
file and bundled license text.

The public hub does not relicense a component repository. Each public release
manifest must name exact component commits and license boundaries. A firmware
binary distribution must also include or provide the exact corresponding
source, build material, modification notices, and license texts required by
the shipped components.

Do not copy a recovery image, vendor binary, private source snapshot, or
qualification artifact into a release merely because it was used during
development. Every release asset must be intentionally inventoried,
hash-bound, and reviewed.

## Conduct-policy attribution

`CODE_OF_CONDUCT.md` is adapted from
[Contributor Covenant 2.1](https://www.contributor-covenant.org/version/2/1/code_of_conduct.html),
stewarded by the Organization for Ethical Source and licensed under
`CC-BY-4.0`. The adaptation shortens enforcement guidance and adds
project-specific privacy and reporting language. That file retains its
separate `CC-BY-4.0` license.

## Trademark notice

HackRF and HackRF One are trademarks of Great Scott Gadgets. Great Scott
Gadgets permits attributed use of the HackRF mark for naming or describing
copies or derived works. HackRF Edge is an independent project and is not
affiliated with, endorsed by, or sponsored by Great Scott Gadgets. See the
[upstream HackRF trademark notice](https://github.com/greatscottgadgets/hackrf/blob/main/TRADEMARK).
