![JobOS logo](docs/assets/logo.png)

# JobOS

JobOS is a Linux-based operating system built in opposition to unnecessary complexity and redundant system architecture.

Designed to be sophisticated, refined, and intentional, JobOS delivers an accessible computing experience without sacrificing depth, flexibility, or user control.

Users are not required to understand the underlying system to use it. However, those who choose to explore it are rewarded with powerful tools, greater control, and deeper customization.

## Design philosophy

- **Purpose over redundancy:** Every component should justify its existence.
- **Accessibility by default:** Technical expertise is not a prerequisite for everyday use.
- **Sophistication by choice:** Advanced capabilities are available to those who seek them.
- **Simplicity without compromise:** Complexity is justified by functionality, not convention.
- **Transparency:** System behaviour should be understandable, inspectable, and documented.
- **User autonomy:** The operating system empowers its users rather than restricting them.
- **Intentional engineering:** Architectural decisions are deliberate and justified.

## Project status

JobOS is currently in early development.

## License

Original JobOS software is licensed under GPL-2.0-only. Third-party components retain their respective licenses.

## Building JobOS

JobOS can be built from source and booted using QEMU.

```bash
make -j"$(nproc)"
make run
```

For host dependencies, development environment setup, kernel configuration, and available build targets, see the [build documentation](docs/build.md).
