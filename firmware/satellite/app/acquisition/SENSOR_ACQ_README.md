# UV26-TMS-V2

Firmware for the second-generation **Thermal Monitoring System (TMS)** developed by **UVic Formula Racing** for the UV26 electric vehicle.

The TMS uses a Main–Satellite architecture to monitor accumulator thermistors. Each Satellite acquires up to 23 thermistor measurements and communicates with the Main over an isolated SPI link. The Main processes incoming measurements and interfaces with the vehicle over CAN.

> **Project status:** Active development. Successful firmware builds and host-side tests do **not** imply completed hardware integration or validated vehicle safety behavior.

## Hardware overview

| Board | MCU | Role |
|---|---|---|
| Main | STM32F407 | Collect Satellite data, process/report temperatures, interface with vehicle CAN |
| Satellite | STM32L151CBT6A | Select thermistors using three analog multiplexers, acquire voltages with the MCU's internal ADC, communicate through LTC6820 |

The October 2026 Satellite schematic uses **three SN74HC4851-Q1 multiplexers** and the **STM32 internal ADC**. The ADS1256 external ADC referenced in older project materials is **not** part of this revised Satellite design.

## Repository areas

- `firmware/main/` — Main STM32 firmware
- `firmware/satellite/` — Satellite STM32 firmware
- `tests/main_tests/temperature_tests/` — temperature conversion SIL tests
- `tests/satellite-tests/` — MUX mapping SIL tests
- `docs/` — architecture, interfaces, requirements, and development guides

## Getting started with Git

Git tracks changes to source code. GitHub hosts the shared repository. A branch is an independent line of development, allowing you to work without directly modifying another developer's branch.

### 1. Install and configure Git

On Windows, install [Git for Windows](https://git-scm.com/download/win). Keep Git Credential Manager enabled and select the installer option that makes Git available from the command line and third-party software. Restart VS Code or PowerShell after installation.

On Fedora, use `sudo dnf install git`; on Ubuntu, use `sudo apt install git`.

Open PowerShell or the VS Code integrated terminal and run:

```sh
git --version
git config --global user.name "Your Name"
git config --global user.email "your-email@example.com"
git config --global --list
```

Replace the example name and email with your own GitHub-associated identity (a GitHub no-reply email also works). These settings identify your commits; they do not log you into GitHub.

### 2. Clone the repository

Make sure you have accepted the repository invitation and can access it on GitHub. Open the repository, select **Code > HTTPS**, and copy the clone URL.

```sh
git clone <repository-url>
cd UV26-TMS-V2
git status
```

Replace `<repository-url>` with the copied URL, without angle brackets. If prompted, authenticate through Git Credential Manager in your browser. Do not enter your GitHub account password as a Git HTTPS password or share access tokens.

If you already cloned the repository, simply open its folder in VS Code instead of cloning again.

### 3. Create your development branch

Use the naming pattern `dev/<subsystem>/<task>` for development work. Use lowercase names and hyphens between words.

Examples:

- `dev/satellite/sensor-daq` — existing Satellite data acquisition work
- `dev/satellite/sensor-acquisition` — sensor acquisition integration
- `dev/main/temperature-conversion` — Main temperature conversion work

**Do not start from an arbitrary branch.** Ask the software lead which branch contains the required dependencies. For the sensor acquisition assignment, the expected starting point is `dev/satellite/sensor-daq` once the lead confirms the ADC and MUX changes have been pushed and the branch builds.

From the repository root, with a clean working tree:

```sh
git status
git fetch origin
git branch -a
```

Once the lead confirms the starting branch, create your own branch directly from its latest remote version:

```sh
git switch -c dev/satellite/sensor-acquisition origin/dev/satellite/sensor-daq
git branch --show-current
git status
```

`git switch -c` creates a new local branch and switches into it. The final argument specifies the starting point. The current branch should now be `dev/satellite/sensor-acquisition`.

If the lead specifies a different starting branch, replace the `origin/dev/satellite/sensor-daq` argument accordingly. If your new branch name already exists, ask the lead before proceeding.

Publish your branch to GitHub:

```sh
git push -u origin dev/satellite/sensor-acquisition
```

The `-u` option establishes an upstream tracking branch so future pushes and pulls can use shorter commands.

### 4. Switch between existing branches

```sh
git status
git branch
git switch dev/satellite/sensor-acquisition
```

`git branch` lists local branches; the asterisk marks the current branch. `git branch -a` also lists remote-tracking branches. To switch to another existing local branch, replace the branch name in `git switch`.

Before switching, commit your intended changes or ask the lead how to handle unfinished work. Do not discard changes just to switch branches.

### 5. Everyday workflow

Before editing, confirm you are on your own branch and update it from its upstream:

```sh
git branch --show-current
git status
git pull --ff-only
```

After editing and testing, inspect and commit your changes:

```sh
git status
git diff
git add firmware/satellite/app/acquisition/sensor_acquisition.c
git diff --cached
git commit -m "Implement single-sensor ADC acquisition"
git push
```

Stage any additional intended files explicitly, such as the corresponding header. `git add` stages changes, `git commit` saves a local snapshot, and `git push` uploads commits to GitHub.

When your task is ready, open a pull request on GitHub from your development branch into the integration branch specified by the software lead. Include a summary, build/test results, and any known limitations. Do not merge your own pull request without approval.

If Git reports a conflict, a rejected push, or a divergent branch, ask for help. Do not use force pushes, hard resets, or destructive cleanup commands to resolve unfamiliar errors.

## Firmware build

Install STM32CubeCLT, VS Code, CMake and Ninja as required by the project's toolchain configuration. From the repository root, for Satellite development:

```sh
cd firmware/satellite
cmake --list-presets
cmake --preset Debug
cmake --build --preset Debug
```

For Main development, use `firmware/main` instead. Check that the files you modified are actually registered in the relevant `CMakeLists.txt` and compiled. Do not commit generated build directories or binaries.

## Quick start: host-side tests

Install CMake, Ninja, and a working native C compiler (such as GCC), and run from the repository root in PowerShell or a Linux shell:

```sh
cmake -S tests/main_tests/temperature_tests -B tests/main_tests/temperature_tests/build -G Ninja
cmake --build tests/main_tests/temperature_tests/build
ctest --test-dir tests/main_tests/temperature_tests/build -V

cmake -S tests/satellite-tests -B tests/satellite-tests/build -G Ninja
cmake --build tests/satellite-tests/build
ctest --test-dir tests/satellite-tests/build -V
```

The latest reported successful runs covered **45 Main checks** and **30 Satellite checks**. These test portable logic, not on-board ADC, SPI, or CAN operation. See [Development and Testing](docs/development-and-testing.md) for Windows/Linux prerequisites and troubleshooting.

## Documentation

| Document | Purpose |
|---|---|
| [Firmware Architecture](docs/firmware-architecture.md) | Design principles, implementation baseline, proposed execution model, module boundaries |
| [Development and Testing](docs/development-and-testing.md) | Windows/Linux SIL build and test procedures |
| [Hardware–Software Interface](docs/hardware-software-interface.md) | Board signals, ADC/MUX interface, communication boundaries, configuration checks |
| [Software Requirements](docs/software-requirements.md) | Draft traceable behavior requirements and verification plans |

## Engineering principle

**Simplify, then add lightness.** Prefer the simplest firmware architecture that can be shown to satisfy timing, functional, safety, and maintainability requirements. FreeRTOS removal, DMA avoidance, and a cooperative superloop are **proposals under evaluation**, not confirmed implementation decisions.

## Contributing

Keep hardware-specific code separate from portable application logic where practical. Add or update host-side tests for portable behavior changes. Verify `.ioc` settings against the approved schematic before relying on MCU pin assignments. Document changes to communication formats, timing assumptions, and fault behavior. Build and test your changes before submitting a pull request, and report any failures honestly.
