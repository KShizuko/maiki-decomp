# Maiki Server

A game server for Eudemons Online, client patch 1128: MsgServer, NpcServer and AccountServer, with the whole game database in English.

## What you need

- Windows, and Visual Studio 2026 (version 18), Community or above, with "Desktop development with C++": MSVC v145, Windows SDK 10.0.26100, C++ MFC for v145
  (x86), C++ CMake tools for Windows.
- MariaDB 10.11 on 127.0.0.1:3306 (tested with 10.11.16, through the bundled MariaDB Connector/C 3.3.19).
- A 1128 client. The servers need its `map` and `PuzzleSave` folders and three of its settings files. They must be the client's own: with other maps the client
  and the server disagree about where a player can walk.

## Build

In a "Developer PowerShell for VS 2026", in this folder. First the bundled MariaDB connector, once:

```powershell
cmake -S vendor\mariadb-connector-c-3.3.19-src -B vendor\build -G "Visual Studio 18 2026" -A Win32 -DWITH_UNIT_TESTS=OFF -DWITH_CURL=OFF -DWITH_SSL=SCHANNEL -DCLIENT_PLUGIN_REMOTE_IO=OFF "-DCMAKE_C_FLAGS_INIT=/D_USE_32BIT_TIME_T"
cmake --build vendor\build --config Release --target mariadbclient libmariadb
```

then the servers:

```powershell
msbuild maiki.sln /m /p:Configuration=Release /p:Platform=Win32 "/t:MsgServer;NpcServer;AccountServer"
```

The programs go to `bin\Release`. Only Win32 (x86) can be built.

## Tests

```powershell
msbuild maiki.sln /m /p:Configuration=Release /p:Platform=Win32
vstest.console (Get-ChildItem bin\Release\*_tests.dll).FullName /Platform:x86
```

## The databases

With MariaDB running, and `$m` the path of its `mariadb.exe`:

```powershell
& $m -uroot --host=127.0.0.1 -e "CREATE DATABASE my CHARACTER SET latin1; CREATE DATABASE account CHARACTER SET latin1"
cmd /c "`"$m`" -uroot -h127.0.0.1 --default-character-set=latin1 --binary-mode my < database\my.sql"
cmd /c "`"$m`" -uroot -h127.0.0.1 --default-character-set=latin1 --binary-mode account < database\account.sql"
& $m -uroot --host=127.0.0.1 -e "CREATE USER 'maiki_ms'@'127.0.0.1' IDENTIFIED BY 'change_me'; GRANT ALL ON my.* TO 'maiki_ms'@'127.0.0.1'; CREATE USER 'maiki_acc'@'127.0.0.1' IDENTIFIED BY 'change_me'; GRANT SELECT, INSERT, UPDATE, DELETE ON account.* TO 'maiki_acc'@'127.0.0.1'"
```

| database | file | used by |
|---|---|---|
| `my` | `database\my.sql` | MsgServer, NpcServer: the complete game and its characters |
| `account` | `database\account.sql` | AccountServer: accounts, passwords, VIP levels, logins |

Loading `my.sql` again erases every character, `account.sql` every account. A character belongs to an account by its number (`cq_user.account_id`), so save and
restore the two together.

### The accounts

| account / password | character | |
|---|---|---|
| izanami / izanami | Izanami[PM] | Paladin, female |
| izanagi / izanagi | Izanagi[GM] | Mage, male |

Both are level 137, the highest, and stand in Cronus with VIP 6, the best equipment of their class (+12, soul 9, two SuperAmber in every piece), every skill of
their class, 100,000,000 gold, 1,000,000 EPs and four eudemons of level 137 and 109 stars:

- Izanami: BaneJabberwock, DreadJabberwock, Vanquisher, UniversalXO
- Izanagi: DreadJabberwock, BaneJabberwock, VenusPhantom, BloodPhantom

`[PM]` or `[GM]` in a name gives the game masters' commands of `docs\USAGE.md`; `[PM]` is the higher rank. More accounts, and VIP: the same guide, sections 7 and 8.
**Change these passwords, or delete the accounts, before anyone else can reach the server.**

## Run

`distributable\` holds the two server folders with their settings. Add the programs and the client's files (`$c` is the client's folder):

```powershell
Copy-Item bin\Release\MsgServer.exe, bin\Release\NpcServer.exe distributable\GameServer
Copy-Item bin\Release\AccountServer.exe distributable\AccountServer
Copy-Item "$c\map", "$c\PuzzleSave" distributable\GameServer -Recurse
New-Item -ItemType Directory -Force distributable\GameServer\ini, distributable\GameServer\gmlog, distributable\GameServer\playeronline | Out-Null
Copy-Item "$c\ini\GameMap.ini", "$c\ini\TerrainNpc.ini", "$c\ini\AdditiveSize.ini" distributable\GameServer\ini
powershell -NoProfile -ExecutionPolicy Bypass -File tools\verify-dat.ps1 -Client $c -Out distributable\GameServer\verify.dat
```

The last line makes `verify.dat`, without which MsgServer does not start: 53 records of five whole numbers, each a place out of one of the client's 3D models
(the middle key frame of its motion). The game masters' `/StartCheckAuthCode` asks a client for one of them and compares. The tool only reads the client's files.

Start MariaDB, `AccountServer.exe`, `MsgServer.exe` (wait for `Init OK`), `NpcServer.exe`, each from its own folder. Close NpcServer, MsgServer (it needs about half a
minute) and AccountServer. Restart the game servers at least every three weeks: their timers stop after about 24 days.

### The client

- In its `ini\GameSetUp.ini` it needs the section `[AccountServer]` with the line `91U=0`; without it nobody can log in.
- Its server list must name the AccountServer's address, port 9958, and the server name `Maiki`.
- `ACCOUNT_IP` in `GameServer\shell.ini` is the address the client is sent to after the login: `127.0.0.1` when client and servers share a machine, otherwise the
  address of this machine that the client's can reach. The game port is 5816, the port between the servers 9865.

### Settings that must agree

Every name, address and password in these files has at most 15 characters: a longer one is cut off without a word.

- The server name: `SERVERNAME` in `GameServer\shell.ini`, `GameServer\config.ini`, `AccountServer\account.ini`, and the client's list.
- MsgServer's login: `LOGINNAME` and `PASSWORD` in `GameServer\shell.ini` and `AccountServer\account.ini`.
- The databases: `my` in `GameServer\gameserver.cfg` (MsgServer) and `GameServer\shell.ini` (NpcServer), `account` in `AccountServer\gameserver.cfg` and `config.ini` `DATABASENAME`. A password
  must not be empty.
- `ENABLELOGINDELAY` in `AccountServer\config.ini`: seconds before logins are taken after a start. 0 suits one game server; with several, more than `POINTFEEINTERVALSECS`.

The windows, the console and the game masters' commands are in `docs\USAGE.md`.

## Third-party code

`vendor/mariadb-connector-c-3.3.19-src` is MariaDB Connector/C 3.3.19, unmodified, under the GNU Lesser General Public License 2.1 (its `COPYING.LIB`; the zlib it
bundles under its own licence, `external/zlib/LICENSE`). The servers link it statically; its full source is here, so they can be rebuilt against a changed copy.