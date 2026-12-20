# ADR 0004 — Versioning and Release Management

**Status:** Accepted  
**Date:** 2026-12-20

## 1. Context

JobOS requires a consistent versioning and release management strategy that identifies system releases, communicates development progress, and supports historical traceability.

JobOS consists of multiple independently versioned components. Its system version must therefore be maintained independently of individual component versions.

## 2. Requirements

The versioning and release management strategy shall:

- Uniquely identify system releases.
- Communicate the nature of changes between releases.
- Support initial development without requiring backward compatibility.
- Provide version information independently of Git metadata.
- Maintain traceability between released versions and repository commits.
- Support structured release preparation and validation.

## 3. Alternatives considered

### 3.1 Versioning schemes

**Sequential versioning**

Assigns an incrementing number to each release. Although simple, it provides limited information about the nature of changes.

**Calendar versioning**

Identifies releases using their release date. This is suitable for time-based release schedules but does not directly communicate functional changes.

**Semantic Versioning**

Uses major, minor, and patch version numbers to communicate the nature of changes. This approach supports incremental development and established release conventions.

A Semantic Versioning-style scheme was selected.

### 3.2 Version storage

**Git-derived versioning**

Derives version information from repository tags. This avoids maintaining a separate version definition but depends on the availability of Git metadata or externally supplied version information.

**Dedicated version file**

Stores the system version in a tracked file. This provides a simple, accessible version definition independently of Git metadata but requires synchronization with release tags.

**Global configuration**

Stores version information alongside system configuration. This provides direct integration with system composition but unnecessarily couples system identity to configuration.

A dedicated version file was selected.

## 4. Decision

### 4.1 Version format

JobOS shall use the following version format:

```text
MAJOR.MINOR.PATCH
```

Version increments shall follow these general conventions:

| Version component | Purpose |
|---|---|
| MAJOR | Backward-incompatible changes to established public interfaces after version 1.0.0 |
| MINOR | Introduction of new functionality |
| PATCH | Bug fixes and corrections |

When a major version is incremented, the minor and patch versions shall be reset to zero.

When a minor version is incremented, the patch version shall be reset to zero.

The version shall represent JobOS as a complete operating system, independently of individual component versions.

### 4.2 Initial development

Initial development shall take place within the `0.x.y` version range.

During this period:

- Backward compatibility is not guaranteed.
- Interfaces and architecture may change as requirements evolve.
- Minor versions shall generally represent new functionality.
- Patch versions shall generally represent fixes and corrections.

The first repeatably buildable and bootable JobOS release shall be designated `0.0.1`.

Version `1.0.0` shall represent the first stable general-purpose release.

The stability and compatibility requirements for version `1.0.0` shall be established before its release.

### 4.3 Pre-release versions

Pre-release identifiers may be used when appropriate:

```text
0.2.0-alpha.1
0.2.0-beta.1
0.2.0-rc.1
```

Pre-release stages shall not be mandatory for every release.

Their use shall depend on the complexity, maturity, and validation requirements of the intended release.

### 4.4 Authoritative version definition

The authoritative JobOS version shall be stored in a tracked file named `VERSION` at the repository root.

The file shall contain a single version identifier in plain text, followed by a newline.

Example:

```text
0.0.1
```

The version definition shall not include a leading `v` prefix.

Build infrastructure shall obtain the JobOS version from this file when generating system metadata and identifying build artifacts.

Version information shall remain available when building from source archives that do not contain Git metadata.

### 4.5 Release preparation

Release preparation shall follow the development workflow established in ADR 0003.

During release preparation:

- The intended release version shall be established.
- The `VERSION` file shall be updated where necessary.
- Intended release functionality shall be validated.
- Relevant documentation shall be updated.
- Release notes shall be prepared.

Release preparation shall focus on stabilization rather than unrelated feature development.

### 4.6 Release validation

Before publishing a final release:

- The intended release objectives shall be satisfied.
- The system shall build successfully from a clean checkout.
- Applicable tests shall pass.
- No known defects shall prevent the intended release functionality.
- Relevant documentation and release notes shall be available.
- The release version shall match the authoritative version definition.

Validation requirements shall evolve alongside system capabilities and available testing infrastructure.

### 4.7 Release identification

Final releases shall be identified using annotated Git tags on the corresponding release commits on `main`.

Release tags shall use the following format:

```text
vMAJOR.MINOR.PATCH
```

For example:

```bash
git tag -a v0.0.1 -m "JobOS v0.0.1"
```

The version represented by the Git tag shall match the contents of the `VERSION` file at the tagged commit.

Published release tags shall not be moved or reused during normal development.

Corrections to published releases shall be delivered through subsequent releases.

### 4.8 Release notes

Each final release shall include release notes describing, where applicable:

- Introduced functionality.
- Resolved defects.
- Significant architectural changes.
- Breaking changes.
- Known limitations.

The storage format and publication mechanism for release notes shall be determined when required.

## 5. Rationale

Semantic Versioning-style conventions provide meaningful release identifiers while accommodating the experimental nature of initial development.

Maintaining a dedicated version file provides a simple and language-independent source of system version information without requiring Git metadata.

Annotated Git tags establish traceability between released versions and repository history.

Release validation and documentation requirements provide a consistent foundation for increasingly mature system releases.

## 6. Consequences

### 6.1 Positive consequences

- Consistent and meaningful release identifiers.
- Clear distinction between functionality additions and fixes.
- Version information independent of Git metadata.
- Traceability between releases and source code.
- Support for experimental and pre-release versions.
- Consistent release preparation procedures.

### 6.2 Negative consequences

- The version file and release tags must remain synchronized.
- Version increments require deliberate classification of changes.
- Release preparation introduces additional validation and documentation responsibilities.
- Compatibility expectations must be defined as the system approaches maturity.

## 7. Reconsideration criteria

This decision shall be reconsidered when:

- The versioning scheme no longer adequately communicates system changes.
- Multiple independently released JobOS editions require different versioning strategies.
- Version synchronization introduces recurring maintenance problems.
- Release or compatibility requirements change substantially.

## 8. Scope limitations

This ADR establishes system versioning, version storage, release identification, and general release requirements.

It does not prescribe:

- Individual component versioning.
- Package versioning.
- Release schedules.
- Automated release pipelines.
- Artifact naming conventions.
- Release signing mechanisms.
- Long-term support policies.
- Detailed backward compatibility guarantees.

These decisions shall be evaluated when their respective requirements emerge.