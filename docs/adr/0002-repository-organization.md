# ADR 0002 — Repository Organization and Component Architecture

**Status:** Accepted  
**Date:** 2026-12-20

## 1. Context

JobOS is intended to evolve into a complete, general-purpose Linux operating system composed of independently developed and maintained software components.

As the project grows, its repository organization must accommodate increasing system complexity while preserving architectural clarity, maintainability, and modularity.

The repository structure should support the incremental introduction, modification, replacement, and removal of system components without introducing unnecessary coupling.

## 2. Requirements

The repository organization shall:

- Establish clear ownership and responsibility boundaries.
- Keep component-specific files together.
- Separate original source code from downloaded dependencies and generated artifacts.
- Support configurable system composition.
- Support explicit relationships between components.
- Avoid redundant build orchestration logic.
- Accommodate future project growth.
- Allow build infrastructure to evolve incrementally.

## 3. Alternatives considered

### 3.1 Role-based organization

Files are grouped according to their responsibilities, such as source code, configuration, scripts, and documentation.

**Advantages:**

- Simple initial repository structure.
- Predictable file locations.
- Clear separation between file types.

**Disadvantages:**

- Component-specific files may be distributed across multiple directories.
- Component ownership becomes less apparent as the project grows.
- Removing or replacing components may require changes throughout the repository.

This approach was rejected as the primary organization strategy.

### 3.2 Component-based organization

Files are grouped according to the components to which they belong.

**Advantages:**

- Strong component ownership boundaries.
- Related files remain together.
- Improved component maintainability and navigation.
- Easier component replacement and removal.

**Disadvantages:**

- Shared infrastructure requires separate organization.
- Component interfaces and responsibilities must be established.
- System-wide configuration requires explicit coordination.

### 3.3 Hybrid organization

Component-specific files are grouped within individual component directories, while shared infrastructure, system-wide configuration, and project documentation occupy dedicated repository locations.

This approach combines component isolation with centralized system integration and was selected as the repository organization strategy.

## 4. Decision

### 4.1 Repository structure

The repository shall use the following top-level organization:

```text
JobOS/
├── components/
├── config/
├── scripts/
├── external/
├── build/
├── docs/
├── Makefile
├── README.md
├── LICENSE
└── .gitignore
```

Directories and files shall be introduced when required. Empty directory structures need not be tracked by Git.

### 4.2 Directory responsibilities

| Directory | Responsibility |
|---|---|
| `components/` | Component definitions and component-specific files |
| `config/` | Global system configuration and component selection |
| `scripts/` | Shared build and development tooling |
| `external/` | Acquired upstream sources |
| `build/` | Intermediate and final build artifacts |
| `docs/` | Project-wide documentation and architectural decisions |

Original component source code shall reside within its respective component directory rather than a centralized source directory.

Downloaded dependencies and generated artifacts shall be excluded from version control in accordance with ADR 0001.

### 4.3 Component ownership

Each component shall own its component-specific information and implementation, where applicable, including:

- Original source code.
- Upstream dependency definitions.
- Configuration files.
- Upstream patches.
- Build instructions.
- Tests.
- Technical documentation.
- Declared relationships with other components.

Components need not contain files or directories for responsibilities that do not apply to them.

The internal directory structure of individual components shall be established as implementation requirements emerge.

### 4.4 System composition

JobOS shall support declarative system composition through global configuration.

Global configuration shall determine which components constitute a particular system configuration and provide relevant system-wide settings.

Component-specific configuration shall remain the responsibility of the respective component.

The system composition mechanism should allow different system configurations to reuse common component definitions.

The configuration format, component selection syntax, and configuration precedence rules shall be determined during implementation.

### 4.5 Component relationships

Dependencies between components shall be declared explicitly.

Component isolation shall refer to the separation of ownership and responsibilities, rather than the absence of dependencies between components.

Components may depend on the outputs or interfaces of other components.

Component build procedures shall not directly invoke the build procedures of other JobOS components.

### 4.6 Centralized build orchestration

Shared build infrastructure shall be responsible for coordinating component builds.

Its responsibilities shall include, as required:

- Determining the components required by the selected system configuration.
- Resolving declared component dependencies.
- Establishing valid build execution ordering.
- Detecting missing dependencies.
- Detecting unsupported circular dependency relationships.
- Avoiding redundant builds of shared dependencies.
- Coordinating parallel execution where dependencies and resources permit.
- Integrating component outputs into the final system.

Component build ordering shall respect declared dependency relationships.

Where build dependencies form a directed acyclic graph, topological ordering may be used to establish a valid execution sequence.

The specific dependency resolution and scheduling algorithms shall be determined during implementation.

### 4.7 Incremental infrastructure development

The component architecture shall be established from the beginning of development.

However, build orchestration and system composition infrastructure shall be implemented incrementally according to demonstrated requirements.

Advanced dependency resolution, scheduling, caching, and configuration mechanisms shall not be implemented solely in anticipation of hypothetical future requirements.

## 5. Rationale

Hybrid repository organization provides clear component ownership while retaining dedicated locations for shared infrastructure and system-wide responsibilities.

Grouping related files within components improves maintainability and reduces the need to modify unrelated repository locations when introducing or replacing components.

Declarative system composition supports the creation of different system configurations without duplicating component implementations.

Centralized build orchestration separates component implementation from system integration. Explicit dependency relationships allow build ordering, dependency validation, and execution optimization to be handled consistently.

Incremental implementation limits initial complexity while preserving the architectural direction of JobOS.

## 6. Consequences

### 6.1 Positive consequences

- Clear component ownership.
- Improved repository navigation and maintainability.
- Reduced coupling between component implementations and build orchestration.
- Explicit dependency relationships.
- Potential for independent component testing.
- Potential for parallel component builds.
- Support for configurable system composition.
- Improved ability to introduce, replace, and remove components.

### 6.2 Negative consequences

- Shared build infrastructure must be developed and maintained.
- Component interfaces and conventions must be established.
- Dependency relationships introduce integration complexity.
- Configuration conflicts may require explicit resolution mechanisms.
- Component isolation may require more initial organization than a purely role-based repository.

## 7. Reconsideration criteria

This decision shall be reconsidered when:

- Component ownership boundaries become unclear or difficult to maintain.
- Shared infrastructure becomes excessively coupled to individual components.
- The repository structure no longer accommodates project growth effectively.
- Dependency or configuration requirements cannot be adequately represented.
- The system composition architecture introduces disproportionate complexity relative to its benefits.

## 8. Scope limitations

This ADR establishes repository organization, component ownership, and build orchestration responsibilities.

It does not prescribe:

- A component definition format.
- A global configuration format.
- Component build interfaces.
- Dependency resolution algorithms.
- Build scheduling algorithms.
- Build caching mechanisms.
- Component output formats.
- System image assembly mechanisms.
- A package management architecture.

These decisions shall be evaluated when their respective requirements are sufficiently understood.