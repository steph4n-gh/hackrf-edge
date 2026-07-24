# Installation boundary

There is currently no authorized public HackRF Edge firmware package or
general-purpose installer.

The P16 qualification record documents a candidate, but distribution of its
qualified private package is not authorized. Do not obtain a similarly named
binary from an unofficial mirror and assume that it is the qualified image.

## What a public package must provide

Before this project can recommend installation, a release must include:

- an explicit experimental version and release authority;
- exact public source repositories and commits;
- checksums for every installable artifact;
- all required corresponding source and license notices;
- a matching HackRF USB image;
- a matching Mayhem aggregate and complete removable-application cohort;
- a portable, fail-closed installer or independently reviewable procedure;
- stock-backup and recovery instructions; and
- a narrowly stated hardware-support boundary.

The release manifest, not a filename, determines artifact identity and role.

## Required installation invariants

A future installer must:

1. identify one unambiguous target;
2. verify board family and flash geometry;
3. verify artifact length, role, and checksum;
4. retain and verify a compatible stock-recovery path;
5. use only the image format intended for the active boot mode;
6. deploy the Mayhem aggregate and applications as one cohort;
7. verify persistent readback where supported;
8. leave antenna bias off unless explicitly requested for compatible
   hardware; and
9. stop on any identity, write, verification, or recovery mismatch.

It must never turn a timeout or ambiguous transcript into apparent success.

## Image-role warning

A ROM-DFU container, a raw RAM executable, a persistent aggregate, a
baseband image, and a removable application are not interchangeable.
Writing a developer `.bin` merely because it contains the candidate name can
target the wrong memory or produce an unbootable system.

## Until a public release exists

Use stock HackRF and Mayhem release procedures. The specifications and
qualification documents in this repository are available for review and
development; they are not an installation authorization.

Read [recovery.md](recovery.md) and [safety.md](safety.md) before evaluating
any future experimental package.
