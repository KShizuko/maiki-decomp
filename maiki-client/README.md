# Maiki Client

Targeting Eudemons Online patch 1128.

## Layout

- `src\3DGameMap` - the map: terrain, layers, map objects, path finding
- `src\3DRole` - the roles, the hero, items, magic, effects; Network: the messages
- `src\BaseCode` - the exe's base code: the timer, the input, MD5, the message packer, the process probe; the ini reader and the heap the DLLs compile too
- `src\C3_CORE_DLL` - C3_CORE_DLL.dll: the 3D engine on Direct3D 9 (include, source)
- `src\Chat` - Chat.dll: the private chat windows
- `src\DataThread` - DataThread.dll: the loading thread
- `src\GameData` - GameData.dll
- `src\graphic` - graphic.dll
- `src\GraphicData` - GraphicData.dll
- `src\HttpNews` - HttpNews.dll: the news reader; TinyXML 2.5.2 in tinyxml
- `src\MyShell` - the application, its dialogs and controls, the resources; MyShell.vcxproj (soul.exe) and ClientLib.vcxproj
- `src\NDSound` - NDsound.dll: sound
- `src\Role3D` - Role3D.dll
- `src\RoleView` - RoleView.dll
- `src\TqPackage` - TqPackage.dll: the .Dnp packages
- `tests\<module>` - a CppUnitTest project per module (`<module>_tests`)
- `props\maiki.props` - the settings every project shares
- `maiki.sln` - the solution

## Third-party code

`src\HttpNews\tinyxml` is TinyXML 2.5.2 by Lee Thomason and others, unmodified, under the zlib licence (in each file).

`src\NDSound`'s `dmutil` and `dsutil` files and `3DSound.cpp` start from Microsoft's DirectX SDK samples and keep
their notices.

## Requirements

- Visual Studio 2026 (Community or above) with the **Desktop development with C++** workload, the **v145** toolset (MSVC 14.50)
  and **C++ MFC for v145 build tools (x86 & x64)**.
- Windows SDK 10.0.26100.0 (Direct3D 9, DirectInput 8 and DirectSound come from it; no DirectX SDK is needed).

## Build

From a Developer Command Prompt (or with the full path to `MSBuild.exe`):

    msbuild maiki.sln /m /p:Configuration=Release /p:Platform=Win32

`Debug` builds the same way. Everything lands in `bin\<Configuration>\`: `soul.exe`, `C3_CORE_DLL.dll`, `NDsound.dll`,
`TqPackage.dll`, `graphic.dll`, `GraphicData.dll`, `DataThread.dll`, `GameData.dll`, `Role3D.dll`, `RoleView.dll`, `Chat.dll`,
`HttpNews.dll`, and the test DLLs (`*_tests.dll`). Intermediate files go to `obj\`. Opening `maiki.sln` in Visual Studio works as well; pick `Win32`.

## Tests

From `bin\Release` (or `bin\Debug`):

    vstest.console.exe (Get-ChildItem *_tests.dll) /Platform:x86

(in PowerShell; all of them together, some rely on another's fixtures; `vstest.console.exe` is under `Common7\IDE\CommonExtensions\Microsoft\TestWindow` in the Visual Studio
folder). Some tests write fixture files next to their sources, under `tests\<module>\fixtures`.

## Run

The client needs the game's data files of patch 1128 (`ani`, `c3`, `data`, `map`, `music`, `sound`, `ini`, `c3.Dnp`,
`data.Dnp`, `server.dat`, `Serverweb.dat`, `version.dat` and the rest of the original folder, without its executables). Put the
built exe and its DLLs into that folder and start it as the launcher did:

    soul.exe blacknull

Any other command line shows an error and quits. The client connects to the address `server.dat`
names, on port 9958.

The files of `distributable` go over the original folder's, to play on a server of one's own:

- `server.dat`: a sample list, one server, `Maiki`, at `127.0.0.1` (binary, its texts scrambled, as the original's).
- `ini\GameSetUp.ini`: the original's with `[AccountServer]` `91U=0`, the older login: the newer one, this patch's default, is the publisher's
  own account system, which a server of one's own does not have. Its addresses are this computer's.
- `ini\Shop.dat`: patch 1130's, with the shop of the castle decorations (1351), which this patch's lacks; the rest is the same.