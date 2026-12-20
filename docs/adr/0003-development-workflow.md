# ADR 0003 — Development Workflow

**Status:** Accepted  
**Date:** 2026-12-20

## 1. Context

JobOS requires a structured development workflow that supports feature development, documentation, system integration, release preparation, and maintenance of released versions.

Although JobOS is initially developed by a single developer, learning professional software development and release management practices is an explicit project objective.

The development workflow should preserve traceability while maintaining clear boundaries between ongoing development and stable releases.

## 2. Requirements

The development workflow shall:

- Separate ongoing development from stable releases.
- Preserve meaningful development history.
- Provide isolated environments for changes.
- Support structured release preparation.
- Support fixes to released versions.
- Establish consistent branch and commit conventions.
- Maintain traceability between development and releases.

## 3. Alternatives considered

### 3.1 Trunk-based development

Development changes are integrated frequently into a single primary branch.

**Advantages:**

- Minimal branch management.
- Frequent integration.
- Reduced risk of long-lived branch divergence.

**Disadvantages:**

- Limited separation between development and release preparation.
- Requires disciplined integration and reliable validation.

### 3.2 GitHub Flow

Changes are developed on short-lived branches and integrated directly into the primary branch.

**Advantages:**

- Simple development workflow.
- Clear change integration boundaries.
- Low administrative overhead.

**Disadvantages:**

- No dedicated development integration branch.
- Limited separation between ongoing development and stable releases.

### 3.3 Git Flow

Development, integration, release preparation, and maintenance are assigned distinct branch responsibilities.

**Advantages:**

- Explicit separation of development and stable releases.
- Structured release preparation.
- Dedicated hotfix procedures.
- Educational value for professional release management.

**Disadvantages:**

- Increased branch management overhead.
- Additional merge operations.
- Potential for branch divergence and integration conflicts.

Git Flow was selected because its structured approach aligns with the educational objectives of JobOS.

## 4. Decision

### 4.1 Branching strategy

JobOS shall adopt an adapted Git Flow branching strategy.

| Branch | Responsibility | Origin | Integration destination |
|---|---|---|---|
| `main` | Stable releases | Permanent | Not applicable |
| `develop` | Development integration | Permanent | Not applicable |
| `feature/*` | Functional development | `develop` | `develop` |
| `docs/*` | Phase-specific documentation | `develop` | `develop` |
| `release/*` | Release preparation | `develop` | `main`, `develop` |
| `hotfix/*` | Released-version fixes | `main` | `main`, `develop` |

Temporary branches shall be deleted after successful integration into all required destination branches.

### 4.2 Branch naming

Temporary branches shall use descriptive names with the appropriate branch prefix.

Examples:

- `feature/kernel-integration`
- `feature/dependency-resolver`
- `docs/project-foundation`
- `release/v0.1.0`
- `hotfix/boot-failure`

Branch names should use lowercase characters and hyphen-separated words.

### 4.3 Documentation workflow

Documentation branches may encompass the documentation activities associated with an individual development phase.

Individual documentation changes shall be committed separately where they represent distinct logical changes.

Phase-specific documentation branches shall be integrated into `develop` before the corresponding development phase is considered complete.

Documentation directly associated with a functional change may be developed alongside that change on its feature branch.

### 4.4 Merge strategy

Branch integration shall use non-fast-forward merge commits.

Squash merging shall not be used as the standard integration mechanism.

This strategy preserves:

- Original development commits.
- Commit identities.
- Branch integration boundaries.
- Commit ancestry.
- Historical traceability.

The development history shall remain accessible from release commits.

A release-oriented view of the `main` branch may be obtained using:

```bash
git log --first-parent --oneline main
```

The cleanliness of the release history shall be achieved through branch responsibilities and history presentation rather than the removal of development history.

Rebasing may be used to organize unpublished development work. Published integration and release history shall not be rewritten during normal development.

### 4.5 Commit conventions

Commits shall follow the Conventional Commits naming convention:

```text
<type>[optional scope]: <description>
```

Common commit types include:

| Type | Purpose |
|---|---|
| `feat` | New functionality |
| `fix` | Bug fixes |
| `docs` | Documentation changes |
| `refactor` | Internal restructuring without intended behavioral changes |
| `test` | Test additions or modifications |
| `build` | Build system and dependency changes |
| `ci` | Continuous integration changes |
| `perf` | Performance improvements |
| `chore` | General maintenance |

Commit descriptions shall be concise and describe the purpose of the change.

Commits should be atomic, representing individual logical changes rather than unrelated modifications.

Where practical, commits should leave the affected functionality in a valid and testable state.

### 4.6 Integration requirements

Before integrating a temporary branch:

- Its intended changes shall be complete.
- Relevant validation shall be performed.
- Unintended modifications shall be excluded.
- Merge conflicts shall be resolved.
- Relevant documentation shall be updated.

Validation requirements shall evolve alongside the project and its available testing infrastructure.

### 4.7 Release integration

Release branches shall originate from `develop`.

Release preparation shall be restricted to activities necessary to stabilize and prepare the intended release.

Completed release branches shall be integrated into `main` and `develop`.

The released commit on `main` shall be identified using an annotated Git tag.

Detailed versioning and release management conventions shall be established in a separate ADR.

### 4.8 Hotfix integration

Hotfix branches shall originate from `main` and address defects affecting the currently released version.

Completed hotfix branches shall be integrated into both `main` and `develop` to ensure that fixes are retained in subsequent development.

## 5. Rationale

Git Flow provides explicit boundaries between development, integration, release preparation, and released-version maintenance.

Although this introduces additional overhead for a single developer, the workflow supports the educational objectives of JobOS.

Non-fast-forward merge commits preserve meaningful development history and explicit integration boundaries.

Maintaining complete commit ancestry improves traceability and supports historical analysis, regression investigation, and future maintenance.

Conventional and atomic commits improve the readability and usefulness of the preserved development history.

## 6. Consequences

### 6.1 Positive consequences

- Clear development and release boundaries.
- Consistent branch integration procedures.
- Preserved development history.
- Improved regression investigation.
- Explicit feature integration boundaries.
- Structured release and hotfix management.
- Experience with professional development workflows.

### 6.2 Negative consequences

- Additional branch management overhead.
- Increased number of merge commits.
- Potential integration conflicts between branches.
- More complex commit graphs.
- Additional discipline required to maintain atomic commits.

## 7. Reconsideration criteria

This decision shall be reconsidered when:

- Branch management overhead becomes disproportionate to its benefits.
- Long-lived branches cause recurring integration difficulties.
- The development workflow obstructs effective collaboration.
- Release management requirements change substantially.
- The workflow no longer supports the educational or technical objectives of JobOS.

## 8. Scope limitations

This ADR establishes development workflow, branch responsibilities, merge strategy, and commit conventions.

It does not prescribe:

- Continuous integration infrastructure.
- Automated testing infrastructure.
- Branch protection rules.
- Mandatory external code reviews.
- Automated release pipelines.
- Detailed versioning conventions.

These mechanisms shall be introduced when justified by project requirements.