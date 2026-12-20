# JobOS — Project Scope

## 1. Project overview

JobOS is an independent Linux-based operating system developed primarily as an educational engineering project.

The project aims to explore the architecture, development, integration, and maintenance of a complete general-purpose desktop operating system.

Fedora serves as a reference for the intended maturity, usability, and functionality of JobOS, rather than as an upstream distribution or a commercial competitor.

The primary measure of success is the knowledge and experience gained throughout development.

## 2. Design philosophy

**Easy to use. Rewarding to master.**

JobOS is designed around the following principles:

- **Purpose over redundancy:** Every component should justify its existence within the system.
- **Accessibility by default:** Technical expertise shall not be a prerequisite for everyday use.
- **Sophistication by choice:** Users seeking greater control shall have access to the tools necessary to explore, configure, and customize their system.
- **Simplicity without compromise:** Complexity is acceptable when it provides meaningful value.
- **Transparency:** System behaviour and architectural decisions should be understandable, inspectable, and documented.
- **User autonomy:** The operating system should empower its users rather than unnecessarily restrict them.
- **Intentional engineering:** Architectural decisions shall be driven by requirements, investigation, and deliberate evaluation.

## 3. Project objectives

### 3.1 Educational objectives

- Develop a comprehensive understanding of Linux-based operating system architecture.
- Understand the responsibilities and interactions of individual system components.
- Investigate and evaluate alternative architectural approaches.
- Develop original components where doing so provides meaningful educational or technical value.
- Improve proficiency in system programming languages and development tools.
- Apply professional software engineering, documentation, version control, testing, and release management practices.

### 3.2 Technical objectives

- Develop an independent, general-purpose Linux desktop distribution.
- Establish a controlled and repeatable build process.
- Maintain a modular and understandable system architecture.
- Support existing Linux applications.
- Provide an accessible desktop computing experience.
- Achieve system stability and performance comparable to established Linux distributions.

## 4. Target platforms

### 4.1 Processor architecture

The initial target architecture is x86-64.

Support for additional processor architectures is outside the initial project scope.

A lightweight ARM64 edition targeting embedded systems may be considered in the future. This possibility shall not impose additional implementation requirements during initial development.

Unnecessary architecture-specific assumptions should be avoided where practical.

### 4.2 Execution environment

QEMU shall serve as the initial execution and testing environment.

Physical hardware support is deferred until JobOS reaches a sufficient level of maturity.

The virtual hardware configuration and execution procedure should be documented and version-controlled to support consistent testing.

## 5. Development environment

Fedora Linux is the initially supported development host.

Development shall initially use a native host toolchain.

The following principles apply:

- Host dependencies shall be documented as they are introduced.
- Required development tools shall be introduced incrementally.
- Distribution-specific assumptions should be avoided where practical.
- Builds should be repeatable from a clean repository checkout on the supported host.

Containerized development environments, additional host distributions, and bit-for-bit reproducible builds may be investigated in later development phases.

These are not initial project requirements.

## 6. Programming languages

JobOS maintains a preferred pool of programming languages from which original components may be implemented.

| Language | Potential application |
|---|---|
| C | Low-level system programming and native interfaces |
| C++ | Native applications and complex system components |
| Rust | Memory-safe system components and utilities |
| Python | Development tooling, testing, and automation |
| POSIX Shell | Portable scripting and orchestration |
| Bash | Host-side scripting and automation |
| Assembly | Architecture-specific low-level implementation |

Language selection shall be evaluated individually for each component based on:

- Functional requirements.
- Performance requirements.
- Memory safety and reliability.
- Runtime and toolchain dependencies.
- Maintainability.
- Interoperability.
- Educational value.

Languages outside the preferred pool may be introduced when their selection is explicitly justified.

Inclusion within the preferred pool does not imply that a language, compiler, or runtime must be included in JobOS.

Build-system and configuration languages shall be evaluated separately according to their respective requirements.

## 7. Software compatibility

Compatibility with the existing Linux software ecosystem is a long-term project requirement.

JobOS shall aim to support existing Linux applications, preferably without requiring application-specific modifications or recompilation.

Compatibility with another Linux distribution's package format or package management infrastructure is not required.

Established interfaces and standards should be preferred where they satisfy project requirements.

JobOS-specific interfaces may be introduced where they provide justified technical or educational value.

## 8. Project milestones

### 8.1 Initial milestone

The initial milestone is achieved when JobOS can be built repeatably and successfully booted within QEMU.

The build and execution procedures shall be documented and sufficient to reproduce the system from a clean repository checkout on the supported development host.

### 8.2 Ultimate milestone

The ultimate project milestone is achieved when JobOS provides a functional desktop environment on physical hardware capable of:

- Installing and running Steam.
- Downloading and installing a game through Steam.
- Running the game with hardware-accelerated graphics.
- Providing a stable and usable gaming experience.
- Achieving gaming performance comparable to Fedora under equivalent test conditions.

Performance acceptance criteria and benchmark methodologies shall be established during the relevant development phase.

This milestone represents an integration objective rather than an immediate development requirement.

## 9. Development approach

JobOS shall be developed incrementally through defined development phases.

Each phase should introduce a manageable set of technical subjects and functional capabilities.

Architectural decisions shall be made when sufficient knowledge of the relevant requirements, constraints, alternatives, and trade-offs has been established.

Existing components may be adopted, replaced, or independently implemented according to their suitability and educational value.

Previous architectural decisions may be reconsidered as the project evolves and new knowledge becomes available.

The project shall avoid introducing unnecessary complexity to accommodate hypothetical future requirements.

## 10. Deferred architectural decisions

The following architectural subjects remain deliberately undecided:

- Bootloader and firmware interface.
- Userspace utilities and shell implementation.
- C standard library.
- Root filesystem organization.
- Init system and service management.
- Persistent storage and filesystem selection.
- Networking infrastructure.
- Package format and package management.
- Graphics and display infrastructure.
- Audio infrastructure.
- Desktop environment.
- Application distribution and compatibility mechanisms.

These subjects shall be investigated during their respective development phases.

Previous experimental implementations shall not be considered permanent architectural commitments.

## 11. Scope evolution

This document establishes the initial project direction and constraints.

It is not intended to define the complete architecture of JobOS or prevent future exploration.

Changes to project scope shall be deliberate, documented, and version-controlled.

The architecture of JobOS shall evolve alongside the knowledge and experience gained throughout its development.