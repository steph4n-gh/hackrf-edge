# HackRF Edge governance

HackRF Edge is maintained in public with an evidence-first release model.

## Roles

- **Maintainers** merge changes, administer repositories, coordinate security
  response, approve qualification language, and authorize releases.
- **Reviewers** provide sustained review in a component or technical area and
  may be delegated ownership of that area.
- **Contributors** propose code, documentation, testing, hardware reports, or
  design work.

`@steph4n-gh` is the initial project maintainer. Additional maintainers are
added after sustained, constructive participation and explicit public
agreement by the existing maintainers.

## Independent conduct escalation

Until a second maintainer is appointed, the project has no independent
project-controlled confidential intake channel for allegations involving the
sole maintainer. Conduct on GitHub should be reported through
[GitHub's abuse-reporting process](https://docs.github.com/en/communities/maintaining-your-safety-on-github/reporting-abuse-or-spam).

For other project conduct, a reporter may request an independent reviewer
without first disclosing sensitive details. The reviewer must be an
unaffiliated, conflict-free open-source community maintainer acceptable to the
reporter. The subject of the report must recuse from access, adjudication, and
enforcement. If no acceptable reviewer can be established, the project will
state that limitation rather than claim an independent resolution.

## Decisions

Routine changes are decided through pull-request review. Maintainers seek
technical consensus and document material tradeoffs.

Changes that alter a wire protocol, compatibility guarantee, safety boundary,
release process, or hardware-support claim require:

1. a public design issue or architecture decision record;
2. identified compatibility and recovery consequences;
3. normative specification and test updates; and
4. maintainer approval.

When consensus is not reached, a maintainer records the decision and rationale
in the relevant issue or pull request.

## Release authority

Only maintainers may:

- declare a component part of a public release;
- authorize firmware or installer assets;
- sign or publish a release manifest;
- broaden a supported-hardware claim; or
- supersede a qualification or erratum.

A release requires exact public source commits, artifact checksums,
corresponding-source compliance, passing public policy checks, recovery
documentation, and an explicit distribution decision. Qualification alone is
not release authority.

## Protocol stewardship

Released protocol versions are immutable. Corrections that do not alter bytes
may be published as errata. Any incompatible semantic or layout change
requires a new protocol version.

The project favors behavior that fails closed when continuity, identity,
integrity, or recovery cannot be established.

## Conflicts and conduct

Maintainers disclose material conflicts of interest when making release,
vendor, or security decisions. Conduct expectations and enforcement are
defined in [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md).
