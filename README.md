# Sonic & Sega All-Stars Racing (Nintendo DS) — matching decompilation

> **Branch `source-merge`: source restructuring.**
> `main` keeps one C file per function (8,465 files). This branch merges them into 1,303 source
> files with 673 shared headers, grouped as the original game's files probably were. 524 of the
> 1,303 are leftovers in `*_parts/` directories that do not yet match when merged
> ([docs/source-organization.md](docs/source-organization.md)).
>
> The branch adds no decompilation progress; it exists to make the code easier to read and edit.
> A commit that changes source lands here only if the rebuilt ROM still has the SHA-1 below.
> File boundaries and many names are inferred, not known. Use `main` for the stable tree.

A work-in-progress matching decompilation of *Sonic & Sega All-Stars Racing*
for Nintendo DS (Europe, `CS3P`). The goal is C/C++ source that rebuilds the
original ROM byte for byte.

You need your own legally dumped ROM. This repository contains no game code,
no assets and no proprietary tools.

| | |
| - | - |
| ROM SHA-1 | `8e89863a57e67aedb4cdfa637bc703adfae170ea` |
| Toolchain | ds-decomp (dsd) 0.12.1, objdiff 3.8.3, wibo 1.2.0 (run with 53-bit x87 precision, see tools/utilities/wibo_fpu53.py), Metrowerks CodeWarrior for NDS |
| Progress | see [STATUS.md](STATUS.md) |

Setup: [INSTALL.md](INSTALL.md). Workflow and rules: [AGENTS.md](AGENTS.md).
Roadmap: [PLAN.md](PLAN.md).

The workflow and tooling are adapted from the
[Sonic Rush decompilation](https://github.com/Wangblows2000/Sonic-Rush-Decomp).
