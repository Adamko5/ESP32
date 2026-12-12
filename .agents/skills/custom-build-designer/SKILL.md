---
name: custom-build-designer
description: Plan or revise custom ESP32 hardware builds in Design Electronics. Check board pin assignments, peripheral conflicts, power, and physical wiring, then save an editable .dez in the project folder.
---

# Custom Build Designer

## Start the project-local tool

Use the [Design Electronics checkout](../../../ExternalTools/designElectronics) listed under [External Tools](../../../ExternalTools/README.md). From the repository root, launch the Windows binary as a stdio MCP subprocess with `--mcp --standalone`. Give the runner the absolute executable path and these two arguments separately.

```powershell
$tool = (Resolve-Path .\ExternalTools\designElectronics).Path
$env:DE_HISTORY_DIR = Join-Path $tool '.local-state/history'
$env:DE_PARTS_DIR = Join-Path $tool '.local-state/parts'
& (Join-Path $tool 'build/Release/designElectronics.exe') --mcp --standalone
```

Use project or session settings for the MCP client. Standalone mode gives the process its own draft and skips discovery of desktop windows. If the binary is missing, rebuild the configured checkout with `cmake --build ExternalTools/designElectronics/build --config Release` or follow the [upstream build guide](../../../ExternalTools/designElectronics/docs/BUILDING.md) to configure it first. See the [MCP tool reference](../../../ExternalTools/designElectronics/docs/MCP.md) for tool arguments.

## Plan, verify, and save

1. Read the build requirements, existing firmware pin assignments, and [hardware inventory](../../../my-hardware.md). Check the exact board and module pinouts against their documentation. Account for reserved and strapping pins, required pin capabilities, shared buses and address conflicts, logic levels, power, and common ground. Flag any unresolved assumptions or conflicts.
2. Use `new_design` or `open_design`, then use `list_parts` and `get_part_info` to confirm the tool's pin labels. Place the parts and draw the physical wiring. Compare the resulting nets in `get_design` against the plan. Simulate where models cover the design, and run DRC if the build includes a routed PCB.
3. Use `save_design` with an absolute path to the project's root folder. Use `design.dez` for a new design and keep the existing filename when updating one. Open the saved file in the desktop app for visual review. Report the file path, checks performed, and anything that still needs hardware verification.
