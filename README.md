# Go to Bed - Fixes

SKSE plugin for Skyrim SE 1.5.97, AE 1.6.1170 and AE 1.7.x, one DLL for all three. Based on [gotobed-se](https://github.com/andrelo1/gotobed-se) by andrelo1 (MIT).

#### REQUIREMENTS

- [Visual Studio 2026](https://visualstudio.microsoft.com/) with the **Desktop development with C++** workload.
- [vcpkg](https://github.com/microsoft/vcpkg)
- [CommonLibSSE-NG](https://github.com/alandtse/CommonLibSSE-NG)

#### ENVIRONMENT VARIABLES

1. **`VCPKG_ROOT`**: path to your vcpkg clone.
2. **`COMMONLIB_SSE_FOLDER`**: path to your CommonLibSSE-NG clone.
3. (optional) **`SKYRIM_MODS_FOLDER`**: each build copies the DLL to `<SKYRIM_MODS_FOLDER>/gotobed/SKSE/Plugins`.

#### BUILDING

From a Developer PowerShell:

```
cmake --preset release
cmake --build build/release
```

#### SETTINGS

`Data/SKSE/Plugins/gotobed.json`. Every group and key is optional, and anything missing uses its default.

```json
{
    "features": { "autoSleepMenu": true },
    "fixes": { "multipleMarkersReservation": true },
    "keys": { "serveTime": -1, "serveTimeMod": -1, "sleep": -1, "sleepMod": -1 }
}
```
