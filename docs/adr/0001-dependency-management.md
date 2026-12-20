# ADR 0001 — Dependency Management

**Status:** Accepted  
**Date:** 2026-12-20

## 1. Context

JobOS relies on external software components that are independently developed, maintained, and versioned by their respective upstream projects.

Including complete copies of these components within the JobOS repository would introduce redundancy, increase repository size, and complicate dependency maintenance.

JobOS requires a controlled, traceable, and repeatable approach to dependency acquisition, version management, integrity verification, and upstream modifications.

The dependency management strategy shall accommodate the evolving architecture of JobOS without imposing premature commitments to specific external components.

## 2. Requirements

The dependency management strategy shall:

- Provide explicit and traceable dependency versions.
- Prevent uncontrolled upstream version changes.
- Verify the integrity of acquired source archives.
- Separate upstream source code from original JobOS source code.
- Support deliberate dependency updates.
- Support controlled modifications to upstream components.
- Enable repeatable dependency acquisition.
- Minimize unnecessary maintenance and infrastructure requirements.

## 3. Alternatives considered

### 3.1 Vendoring

Vendoring involves including complete copies of external source code within the JobOS repository.

**Advantages:**

- Self-contained source repository.
- Independence from upstream download availability.
- Direct access to dependency source code.

**Disadvantages:**

- Increased repository size.
- Duplication of independently maintained source code.
- Additional dependency update and maintenance overhead.

Vendoring was rejected as the default strategy because it introduces unnecessary redundancy.

### 3.2 Git submodules

Git submodules allow external Git repositories to be referenced at specific commits.

**Advantages:**

- Precise dependency revision tracking.
- Access to upstream development history.
- Suitable integration mechanism for independently maintained forks.

**Disadvantages:**

- Additional Git workflow complexity.
- Dependence on external Git repository availability.
- Unnecessary access to upstream development history when only released source code is required.

Git submodules were rejected as the default strategy but may be reconsidered when justified by specific dependency requirements.

### 3.3 Version-pinned source archives

Version-pinned source archives are retrieved from upstream providers using explicitly defined release versions.

**Advantages:**

- Lightweight JobOS repository.
- Clear separation between upstream and original source code.
- Explicit control over dependency versions.
- Straightforward archive integrity verification.
- Limited dependency management overhead.

**Disadvantages:**

- Dependence on upstream source availability.
- Additional source acquisition and preparation tooling.
- No direct access to upstream Git history through the acquired archive.

This approach was selected as the default dependency acquisition strategy.

### 3.4 System-installed dependencies

System-installed dependencies rely on components provided by the host operating system.

This approach may be appropriate for host-side development tools but was rejected as the default strategy for components incorporated into JobOS because it introduces uncontrolled host-specific version dependencies.

### 3.5 Automatic upstream updates

Automatically retrieving the latest upstream versions was rejected because uncontrolled dependency changes could introduce incompatibilities and undermine build consistency.

## 4. Decision

### 4.1 Dependency acquisition

External source dependencies shall be acquired using explicitly version-pinned source archives from official upstream providers.

Dependency definitions shall be maintained in version-controlled project files.

Each dependency definition shall contain sufficient information to identify and acquire the intended source archive, including:

- Dependency identity.
- Selected version.
- Upstream source location.
- Expected SHA-256 checksum.

The specific dependency definition format shall be determined during implementation.

### 4.2 Integrity verification

Source archives shall be verified against their expected SHA-256 checksums before use.

Integrity verification shall apply to both newly downloaded and locally cached archives.

Archives that fail integrity verification shall not be used.

Expected checksums shall be established using trustworthy source information and maintained alongside the corresponding dependency definitions.

Checksum verification establishes consistency with the expected archive contents but does not independently establish upstream authenticity.

### 4.3 Dependency updates

Dependency updates shall be deliberate and version-controlled.

Updating a dependency shall include:

- Updating its version definition.
- Updating its source location where necessary.
- Updating its expected checksum.
- Reviewing compatibility with JobOS.
- Reviewing any associated upstream patches.
- Performing relevant build and functional verification.

Dependencies shall not be updated automatically.

### 4.4 Upstream modifications

Unmodified upstream source code shall be preferred wherever practical.

When modifications are required, targeted changes shall be maintained as version-controlled patches within the JobOS repository.

Patches shall be applied during source preparation, before compilation.

The original upstream archive shall remain unmodified.

Patch application failures shall be treated as source preparation failures and shall not be silently ignored.

Where practical, modifications that provide general value should be contributed to the relevant upstream project.

Patch management infrastructure shall be introduced when required rather than implemented speculatively.

### 4.5 Independent forks

Maintaining independent forks of external components is not the default strategy.

A fork may be considered when the nature, complexity, or maintenance burden of upstream modifications makes patch-based maintenance unsuitable.

The decision to introduce a fork shall be evaluated separately.

### 4.6 Source caching

Previously downloaded source archives shall be retained locally to avoid unnecessary network transfers.

Cached archives shall be reused when available and successfully verified.

The local cache shall not be tracked by Git.

The specific cache directory layout and cache management mechanisms shall be determined during implementation.

Managed source mirrors are outside the initial project scope.

### 4.7 Repository separation

External source code shall reside within the `external/` directory.

Generated build artifacts shall reside within the `build/` directory.

Downloaded archives, extracted upstream source trees, and generated build artifacts shall not be tracked by Git.

Dependency definitions, upstream patches, and JobOS-specific dependency management tooling shall be version-controlled.

## 5. Rationale

Version-pinned source archives provide an appropriate balance between dependency control, maintainability, and implementation complexity for the current scope of JobOS.

Maintaining targeted modifications as patches avoids duplicating complete upstream repositories while allowing JobOS-specific changes to remain independently reviewable and traceable.

Local caching reduces repeated downloads without introducing the operational responsibilities associated with maintaining dedicated source mirrors.

The selected strategy supports incremental development and allows more advanced dependency management mechanisms to be introduced when justified.

## 6. Consequences

### 6.1 Positive consequences

- Reduced repository size.
- Explicit and traceable dependency versions.
- Clear separation between upstream and original source code.
- Repeatable dependency acquisition.
- Integrity verification of downloaded and cached archives.
- Independently reviewable upstream modifications.
- Reduced network usage through local caching.
- Limited initial infrastructure and maintenance overhead.

### 6.2 Negative consequences

- Initial dependency acquisition requires network access unless the required archives are already cached.
- Long-term availability of upstream source archives is not guaranteed.
- Dependency acquisition, verification, and preparation tooling must be maintained.
- Dependency updates require deliberate intervention.
- Upstream changes may invalidate existing patches.
- Local caches consume storage space.
- Version pinning alone does not guarantee bit-for-bit reproducible builds.

## 7. Reconsideration criteria

This decision shall be reconsidered when:

- Upstream source availability becomes unreliable.
- Long-term preservation of historical dependency versions becomes necessary.
- Patch maintenance becomes disproportionately complex.
- Extensive or ongoing modifications justify maintaining an independent fork.
- A dependency cannot be adequately managed through version-pinned source archives.
- Project growth introduces requirements that cannot be satisfied through local caching.

The number of maintained patches alone shall not determine whether an independent fork is necessary. Patch complexity, interdependencies, upstream compatibility, and maintenance effort shall also be considered.

## 8. Scope limitations

This ADR establishes the dependency management strategy, not the selection of individual dependencies.

Specific external components and their initial versions shall be selected through separate technical evaluations.

The following implementation decisions remain deferred:

- Dependency definition format.
- Source acquisition tooling.
- Cache directory layout.
- Cache management mechanisms.
- Patch storage layout.
- Patch application tooling.
- Toolchain version management.
- Bit-for-bit reproducible build infrastructure.

These decisions shall be made when their respective requirements are sufficiently understood.