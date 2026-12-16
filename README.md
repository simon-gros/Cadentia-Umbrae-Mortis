<p align="center">
  <img src="docs/cadentia-banner.webp" width="100%" alt="Cadentia Umbrae Mortis — a gold figure of Death above a riverside village at night">
</p>

<p align="center">
  <em>The Fall of the Shadow of Death</em><br>
  A cooperative dark fantasy action RPG by <strong>Simon Gros</strong>
</p>

<p align="center">
  <a href="docs/Cadentia_Umbrae_Mortis.pdf">Read the story &amp; The Prime Codex</a>
  &nbsp; ◆ &nbsp;
  <a href="docs/GAME_DATA_SHEET.md">Meet the classes</a>
  &nbsp; ◆ &nbsp;
  <a href="docs/ROADMAP.md">Follow development</a>
</p>

> **Early development** · There’s no playable download yet. The first release is planned for Linux and Windows.

## The ferryman is dead. He’s still rowing.

On the way across the river, a man named Senn asks for a hand getting home. Everyone aboard agrees. At the landing, a clerk lifts a tarpaulin. Underneath lies Senn’s body.

Out on the water, he’s already rowing back.

The clerk opens her register. Under river law, you and your companions have just volunteered to crew the ferry. The last people to make that offer signed the page eighty-three years ago.

> “Which of you,” she asks, “is going to finish his shift?”

## One boat, two banks

In *Cadentia Umbrae Mortis*, a promise made together binds the whole party. The planned campaign takes you through the **Dominion of the Fallen Veil**, where even death can leave a person with work to do.

On your first crossing, one of you takes the tiller and steers between half-submerged rooftops. The others have to free a tangled cable and fight off the drowned collectors climbing aboard. You can hand the tiller to a friend, provided they agree to take it.

On the far bank, Senn’s daughter wants to bury her father. Back at the landing, the clerk needs his body to certify his death. Take him home and the parish will shelter you, but the Order will seize the ferry. Leave him behind and his daughter will have an empty grave.

What happens to the people who depend on the crossing? You’ll travel back through the parish to find out.

<p align="center">◆ &nbsp; ◆ &nbsp; ◆</p>

## What we’re building first

The first playable test will put **two Paladins** on the same map. You’ll be able to raise a shield, strike at close range and heal a companion. Three goblins will give you different reasons to switch roles.

| Enemy | What to watch for |
| :--- | :--- |
| **Scavenger** | Unarmed and persistent. It follows you around cover, so keep an eye on your companion’s flank. |
| **Swordsman** | Watch for the moment it draws back its blade. Step out of reach before the swing lands. |
| **Bowyer** | An archer that looks for a clear shot. Break its line of sight and watch where it moves next. |

The goal is to finish the encounter together, recover if both players fall and play again. The ferry crossing belongs to the wider campaign.

## Beyond the first encounter

**How many people can play together?** The current goal is up to **five players** on one map. The original design book describes a smaller party of two to four. Five-player sessions still need testing.

**Which class can I play?** The Paladin comes first. The [class guide](docs/GAME_DATA_SHEET.md) also introduces the Warrior, Rogue, Mage and Bard, including who can heal, cast spells or fight at range.

**Will it come to phones?** Android and iPhone support are planned after the desktop versions. No release date has been set.

---

<details>
<summary><strong>Behind the scenes · Development tools and project files</strong></summary>

The [development roadmap](docs/ROADMAP.md) covers the first two-player test, larger parties and dedicated servers. Each player runs a client. A separate server keeps track of the world so everyone sees the same outcome.

### Development environment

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

### Proposed repository layout

```
Cadentia-Umbrae-Mortis/
├── Source/      # Unreal C++ game modules
├── Content/     # Unreal assets (tracked with Git LFS)
├── Config/      # Unreal project configuration
├── Tools/       # C# tooling and automation
└── Rust/        # Rust crates (Cargo workspace)
```

### Getting started

Build instructions will be added once the project structure is in place. In the meantime you need:

1. Unreal Engine 5.9 built from source ([Epic's GitHub access](https://www.unrealengine.com/en-US/ue-on-github) required)
2. .NET SDK 11
3. Rust stable via [rustup](https://rustup.rs)
4. Git LFS for binary assets

</details>

<p align="center"><sub>Cadentia Umbrae Mortis &nbsp; ◆ &nbsp; Simon Gros &nbsp; ◆ &nbsp; All rights reserved.</sub></p>
