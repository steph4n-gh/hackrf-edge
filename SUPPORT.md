# Support

HackRF Edge is experimental research software, not a commercial support
offering.

## Where to ask

- Use **GitHub Discussions** for setup questions, design discussion, and
  interpretation of public specifications.
- Use **GitHub Issues** for reproducible bugs, documentation defects, feature
  proposals, and sanitized hardware reports.
- Use **GitHub private vulnerability reporting** for security-sensitive
  material.

Before installing or reporting a problem, read:

- [hardware support](docs/hardware-support.md);
- [installation procedure](docs/installation.md);
- [recovery procedure](docs/recovery.md); and
- [safety guidance](docs/safety.md).

## What to include

Provide the candidate or commit, public artifact checksum if applicable,
board revision, PortaPack model, relevant SD information, exact steps, and
terminal result. Remove device serials, volume identifiers, personal paths,
captures, credentials, and private evidence.

## Support boundary

The P16 evidence covers one pre-r6/MAX2837 HackRF One with PortaPack H2+ and
one SD card. Maintainers may help interpret community results from other
hardware, but that does not make those configurations supported.

The project supports only the documented `v0.1.0-alpha.1` evaluation
boundary. It cannot safely support binaries obtained from an unofficial
mirror or a package whose checksum and corresponding source are not in an
authorized release manifest.

There is no warranty of loss-free capture, RF accuracy, fitness for a
particular purpose, or recovery from an interrupted firmware write.
