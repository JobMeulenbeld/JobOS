# ADR 0005 — Licensing

**Status:** Accepted  
**Date:** 2026-12-20

## 1. Context

JobOS is an open-source operating system distribution composed of original project code and independently developed third-party components.

A licensing strategy is required to establish the rights and obligations associated with the use, modification, and distribution of JobOS while respecting the licenses of incorporated third-party software.

## 2. Requirements

The licensing strategy shall:

- Permit the use, modification, and redistribution of original JobOS code.
- Permit commercial and non-commercial use.
- Preserve the open-source nature of distributed derivative works of GPL-covered JobOS code.
- Respect the applicable licenses of third-party components.
- Establish clear license identification conventions.
- Support license compliance when distributing source code and binary artifacts.

## 3. Alternatives considered

### 3.1 MIT License

A permissive open-source license allowing use, modification, and redistribution with relatively limited obligations.

**Advantages:**

- Simple licensing requirements.
- Broad compatibility with other software licenses.
- Minimal restrictions on redistribution.

**Disadvantages:**

- Distributed derivative works may become proprietary.
- Does not require the availability of modified source code.

### 3.2 GNU General Public License version 2

A copyleft license permitting use, modification, and redistribution while requiring distributed derivative works covered by the license to retain applicable GPL licensing and source code obligations.

**Advantages:**

- Preserves software freedoms for recipients.
- Requires corresponding source availability when distributing covered binaries.
- Compatible with the licensing of the Linux kernel when combining compatible code.
- Established adoption within the Linux ecosystem.

**Disadvantages:**

- More extensive distribution obligations than permissive licenses.
- Compatibility restrictions when combining code under different licenses.
- Requires deliberate license compliance management.

### 3.3 GNU General Public License version 3

A later version of the GPL containing additional provisions concerning patents, installation information, and other software freedom protections.

**Advantages:**

- Additional protections for software freedoms.
- More explicit patent-related provisions.

**Disadvantages:**

- Additional compliance considerations.
- Incompatible with GPL-2.0-only code when combined into a work requiring compatible licensing.

GPL-2.0-only was selected as the default license for original JobOS code.

## 4. Decision

### 4.1 Project license

Original JobOS software shall be licensed under the GNU General Public License version 2 only.

The corresponding SPDX license identifier shall be:

```text
GPL-2.0-only
```

The complete license text shall be maintained in the root-level `LICENSE` file.

The project license shall not automatically extend to independently licensed third-party components.

### 4.2 Third-party components

Third-party components shall retain their applicable licenses.

Before incorporating third-party software, its licensing terms shall be evaluated with respect to its intended use, modification, integration, and distribution.

Existing copyright notices, attribution requirements, license texts, and other applicable notices shall be preserved.

The incorporation of third-party software shall not imply that the software has been relicensed under the JobOS project license.

### 4.3 License compatibility

License compatibility shall be evaluated when combining code from independently licensed software into a single work.

Independent software components may be distributed together where their respective licenses permit such distribution.

The inclusion of independently licensed components within a JobOS system image shall not, by itself, imply that those components become subject to the JobOS project license.

The applicable licensing obligations shall be evaluated according to the actual integration and distribution mechanisms.

### 4.4 Source file identification

Original JobOS source files shall include an SPDX license identifier wherever their file format supports comments.

Source file headers shall also identify the applicable copyright holder.

Example for C, C++, and Rust:

```c
// SPDX-License-Identifier: GPL-2.0-only
// Copyright (C) 2026 Job Meulenbeld
```

Example for Python and shell scripts:

```python
# SPDX-License-Identifier: GPL-2.0-only
# Copyright (C) 2026 Job Meulenbeld
```

Where a script requires a shebang, the shebang shall remain the first line.

Third-party source files shall retain their applicable licensing and copyright notices.

SPDX identifiers shall supplement rather than replace applicable license texts and distribution obligations.

Additional source documentation conventions shall be established when required.

### 4.5 Third-party license documentation

JobOS shall maintain documentation identifying the applicable licenses of incorporated third-party components.

Where applicable, this documentation shall include:

- Component identity.
- Component version.
- Applicable license or licenses.
- Upstream source location.
- Required attribution and notices.
- Relevant distribution obligations.

The documentation mechanism shall evolve alongside the component architecture and dependency management infrastructure.

### 4.6 Distribution compliance

Before distributing JobOS source code, binaries, or system images, the applicable licensing obligations shall be evaluated and satisfied.

Depending on the included components, these obligations may require:

- Providing corresponding source code or another license-compliant means of obtaining it.
- Providing applicable modifications and build scripts.
- Including license texts.
- Preserving copyright and attribution notices.
- Satisfying additional component-specific distribution requirements.

The dependency management strategy established in ADR 0001 shall support source traceability and compliance activities.

Dependency pinning, source availability, and patch tracking shall not be considered sufficient evidence of license compliance on their own.

### 4.7 Independently licensed applications

JobOS may support the execution of independently licensed applications, including proprietary applications.

The execution of an independent application on JobOS shall not, by itself, require that application to adopt the JobOS project license.

The redistribution of such applications shall remain subject to their respective licensing terms.

## 5. Rationale

GPL-2.0-only aligns with the objective of preserving the open-source nature of original JobOS software and its distributed derivative works.

The selected license permits commercial and non-commercial use while maintaining applicable copyleft obligations.

Explicit licensing boundaries allow JobOS to incorporate independently licensed components without incorrectly imposing the project license on the entire software ecosystem.

SPDX identifiers provide standardized and machine-readable license identification with minimal source file overhead.

## 6. Consequences

### 6.1 Positive consequences

- Clear licensing of original JobOS software.
- Preservation of applicable software freedoms.
- Explicit third-party licensing boundaries.
- Standardized source file license identification.
- Improved license traceability.
- Support for automated license analysis in the future.

### 6.2 Negative consequences

- Third-party license compatibility requires evaluation.
- Distribution introduces license compliance responsibilities.
- Source code and build information may need to accompany distributed artifacts.
- Copyright and licensing information must be maintained as the project evolves.

## 7. Reconsideration criteria

This decision shall be reconsidered when:

- Licensing restrictions prevent necessary component integration.
- Project ownership or contribution requirements change substantially.
- Distribution requirements introduce significant licensing complications.
- Independently developed JobOS components require different licensing strategies.

Any licensing change shall respect existing license obligations and the rights of applicable copyright holders.

## 8. Scope limitations

This ADR establishes the default software license, source file identification conventions, third-party licensing boundaries, and general compliance requirements.

It does not prescribe:

- Automated license scanning infrastructure.
- Software bill of materials generation.
- Contributor license agreements.
- Developer Certificate of Origin requirements.
- Trademark policies.
- Separate licensing policies for documentation and artwork.
- Specific source code distribution mechanisms.

These matters shall be evaluated when their respective requirements emerge.