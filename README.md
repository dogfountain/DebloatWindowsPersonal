# DebloatWindowsPersonal

Just a fun way of learning some C. Feel free to add changes.

Tweaks taken from [CTT WinUtil](https://github.com/ChrisTitusTech/winutil), shout out to Chris on his amazing tool.

This executable simply runs the tweaks and changes I want from Chris's WinUtil without having to manually select them.

## What it does

Run as administrator, it asks once and then goes through four steps (`debloat.c`):

1. Telemetry tweaks: registry values, services and scheduled tasks (`modules/tweaks.c`)
2. Sets a list of services to manual start (`modules/setManual.c`)
3. Disables features through the registry (`modules/disableFeatures.c`)
4. Removes Copilot and preinstalled apps (`modules/uninstallApps.c`)

There is no undo and it does not make a restore point. Those four files are the full list of what gets changed, so read them before you run it.

## Get it

Download `Debloat.exe` from [Releases](../../releases). It is built by GitHub Actions from the source at that tag, with its SHA-256 next to it.

## Build it yourself

```
clang debloat.c modules/tweaks.c modules/setManual.c modules/disableFeatures.c modules/uninstallApps.c -o Debloat.exe
```
