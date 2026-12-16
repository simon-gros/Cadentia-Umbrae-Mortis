<p align="center">
  <img src="docs/cover.jpg" alt="Cadentia Umbrae Mortis cover: a hooded reaper with a scythe above the title in gold on black" width="100%">
</p>

# Cadentia Umbrae Mortis

*Latin: "The Falling of the Shadow of Death"*

> **Status: early development.** Nothing here is playable yet. Expect missing pieces, broken builds and big changes.

**Cadentia Umbrae Mortis** is a video game in development. It's built with Unreal Engine 5. Gameplay and engine code is in C++, tooling and build automation is in C#, and standalone systems and utilities are in Rust.

The title borrows the Vulgate phrase *umbra mortis* ("the shadow of death", Psalm 23:4). *Cadentia* means falling, descent or cadence.

## Toolchain

The project is currently developed on Linux (x86_64) with these versions:

| Component | Version | Role |
|---|---|---|
| Unreal Engine | 5.9.0 (source build, `UE5` branch) | Game engine and editor |
| C++ (Clang) | 23.1.7 (system) / UE-bundled `v26_clang-20.1.8` | Engine and gameplay code |
| C++ (GCC) | 16.2.1 | System builds and native tooling |
| CMake | 4.5.1 | Native and third-party builds |
| C# / .NET SDK | 11.0.101 | Build tooling (UnrealBuildTool, automation, editor utilities) |
| Rust | 1.100.1 (stable, `x86_64-unknown-linux-gnu`) | Standalone systems and tooling |
| Cargo | 1.100.1 | Rust build and package manager |

Unreal Engine builds C++ modules with its own bundled Clang toolchain. The system compilers are used for code outside the engine.

## Repository layout

The layout is still settling. A rough plan:

```
Cadentia-Umbrae-Mortis/
├── Source/      # Unreal C++ game modules
├── Content/     # Unreal assets (tracked with Git LFS)
├── Config/      # Unreal project configuration
├── Tools/       # C# tooling and automation
└── Rust/        # Rust crates (Cargo workspace)
```

## Getting started

Build instructions will be added once the project structure is in place. In the meantime you need:

1. Unreal Engine 5.9 built from source ([Epic's GitHub access](https://www.unrealengine.com/en-US/ue-on-github) required)
2. .NET SDK 11
3. Rust stable via [rustup](https://rustup.rs)
4. Git LFS for binary assets

## License

All rights reserved, until a license is chosen.
