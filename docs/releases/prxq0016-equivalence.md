# P16 public-source equivalence

This record binds the public `v0.1.0-alpha.1` package to the firmware bytes
qualified as P16 without publishing device-specific or private laboratory
evidence.

## Inputs

| Input | Identity |
| --- | --- |
| Mayhem source | `ef349833d3bb496477809478fa218ed4697e809e` |
| HackRF source | `13ea6518c6d3348c682b11ffcd0abe3482abf855` |
| Build image | `sha256:aa3842b2adc497c4f5d15b9e1a26621e8813590d5f435c543718ddc47d335112` |
| Build script | `7386b683f9c916eec37e2a2b609aa035959d69882dbe11c6a8901aa1dc1a98e8` |
| Version string | `prxq0016` |
| `SOURCE_DATE_EPOCH` | `0` |
| Build network | disabled |

The source publication changed only the HackRF submodule URL and synthetic
device identities in host test fixtures. Neither change participates in
firmware output.

## Rebuild command

The pinned build image is Linux/arm64. Pull it before disabling the build
network. Extract the release source archive into a disposable, writable
directory, clone or download this umbrella repository at the release tag, and
run:

```sh
SOURCE="$PWD/hackrf-edge-v0.1.0-alpha.1-source"
BUILD="$PWD/build-v0.1.0-alpha.1"
EDGE_HUB="$PWD/hackrf-edge"
IMAGE="ghcr.io/steph4n-gh/hackrf-edge-build@sha256:aa3842b2adc497c4f5d15b9e1a26621e8813590d5f435c543718ddc47d335112"

docker pull "$IMAGE"
mkdir "$BUILD"
docker run --rm --platform linux/arm64 --network none \
  -e VERSION_STRING=prxq0016 \
  -e SOURCE_DATE_EPOCH=0 \
  -v "$SOURCE:/work/source" \
  -v "$BUILD:/work/build" \
  -v "$EDGE_HUB/scripts/build_v0.1.0-alpha.1.sh:/work/build-release.sh:ro" \
  -w /work/build \
  "$IMAGE" /bin/sh /work/build-release.sh
```

The source directory must be disposable and writable because the upstream
HackRF build generates libopencm3 outputs inside its source subtree. The
script runs the exact CMake cache profile, source tests, linked-image
verifiers, and package targets used for the public equivalence lanes.

## Method

Two clean source lanes were built independently from the public commits with
the pinned Linux/arm64 container and no network access. Both lanes completed
the source tests, layout checks, firmware builds, aggregate packaging, and
removable-app packaging.

Each of the following outputs matched across both public lanes and matched
the qualified P16 bytes:

- PRX1 compatibility probe;
- Mayhem application;
- Mayhem baseband;
- HackRF USB persistent image;
- HackRF DFU image;
- HackRF RAM image;
- 1 MiB persistent aggregate;
- complete `.ppfw.tar` cohort; and
- Precision RX removable application.

Only the aggregate and complete cohort are installable release assets. The
developer outputs are listed here solely to describe the equivalence gate.

## Public artifact checks

| Artifact | Bytes | SHA-256 |
| --- | ---: | --- |
| Persistent aggregate | 1,048,576 | `e45295c31dcc08b5008b3abc92d3ce2da2254883b14292341f57da56a654884d` |
| Complete cohort | 2,826,240 | `45b378d0b4cd9176b37bd96533f4a97896f88d64a317842b96952bdea0c0feae` |
| Precision RX inside cohort | 36,576 | `f6d931aab050ac57811db1004baef479ab3bdea40f9ae053bbdb4ef360ae9cfc` |
| Corresponding source | 283,161,380 | `3d8ffc252b2bd93a1caf1490752df25859a3d6f73b6843ed43a0a10489d13067` |

The release manifest is the distribution authority. The original qualified
seal remains private and non-distributable; this separately reviewed public
package contains only the selected source and exact release bytes.
