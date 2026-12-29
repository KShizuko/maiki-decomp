# Using the three servers

How to read the servers' windows and how to operate them, once they are set up.

Starting and stopping, `/giveback`, `/awarditem` and part of the other commands have been tried; the rest was read from the program. Odd behaviour marked
"as 2008" is the original's own. What is not the original's is marked **added**.

## 1. Game masters

The **character's name** decides; there is no flag in the database.

- **GM**: the name contains `[GM]` or `[PM]`. **PM**, the higher rank: the name contains `[PM]`.
- To make one: create the character, leave the game, then `UPDATE cq_user SET name='Somebody[PM]' WHERE name='Somebody';`. The whole name has at most 15 characters.
- Everything a game master says, commands included, is written to the `gmlog` folder. The folder must be there: the server does not make it.
- A PM also gets the scripts' steps as lines in the chat (`1000160: [0,0]. type[1001] ...`), as 2008; a GM does not.

## 2. The windows

**MsgServer.** Top left: start time, clock, and the milliseconds each thread needs per round (average and maximum; a rising number means a slow server). Top
right: players online and the most so far, logins and logouts in five minutes, traffic. Below: messages. The line at the bottom with **Send** is the
console (section 3), not chat. **Close** asks first and then stops the server; it does not warn the players. The panels are also written to
`Game server online.txt`.

**NpcServer.** Its round time, its monsters and its messages. **Close** asks first. **Do not press "no use", nor Enter in this window:** that button ends the
program at once.

**AccountServer.** Uptime, thread activity, the game servers' state, logins, players online, and messages. In the window menu (the icon at the top left), "About" has the button
**Allow login**: it ends a login wait early (`ENABLELOGINDELAY`; it is 0 here, so there is none).

## 3. The MsgServer console

| command | what it does |
|---|---|
| `broadcast <text>` | a message to every player |
| `shutdown` | only **announces** the shutdown to the players; it stops nothing |
| `kickoutall` | disconnects every player and closes the server for players until it is started again; it does not ask |
| `restartserver` | after `kickoutall`: the server starts again |
| `restartwindows` | after `kickoutall`: **restarts the computer** |
| `setmaxplayer <n>` | the most players, until the next start |
| `kickoutcheat <n>` | which kinds of cheating disconnect a player (a bit mask), until the next start |

## 4. In-game commands

Typed in the chat, starting with `/`. Upper and lower case do not matter. With missing numbers most commands do nothing and say nothing. **GM** and **PM** name the rank needed; a dash means everyone. A Chinese name in brackets is
2008's own and still works; the English one beside it is **added**.

### Moving and looking

| command | rank | does |
|---|---|---|
| `/chgmap <map> <x> <y>` | GM | go to a map, e.g. `/chgmap 1000 270 390` (Cronus) |
| `/fly <x> <y>` | GM | go to a place on this map |
| `/find <name>` | GM | go to a player |
| `/pos` | - | your coordinates |
| `/mapdata <x> <y>` | GM | the data of a map cell |
| `/player all`, `/player map` | account 1 to 1000 | players online; players on this map |
| `/QueryRole [id]`, `/statuslist [id]` | PM | details, or active states, of a player or monster; without a number, yours |
| `/server_version` | - | the server's title |
| `/version` | GM | 2008's build time, as 2008 |

### Items and money

| command | rank | does |
|---|---|---|
| `/awarditem <item>` | PM | one item |
| `/awarditem <item> <bonus> [soul] [gem1] [gem2] [fire] [water] [earth] [wind]` | PM | **added:** one piece of equipment with extras, below |
| `/awardmoney <n>`, `/awardwood <n>` | PM | gold; wood |
| `/giveback` | GM | give stolen goods back, below |
| `/bonus` (`/奖品`) | - | claim a waiting bonus of your account |
| `/lotterytest <times> <type> <colour>` | PM | draws from the lottery as a test; the result goes to `gmlog` |

**`/awarditem` with extras.** Values from the left; leave off what you do not need, write 0 to skip one.

| value | allowed | meaning |
|---|---|---|
| item | the number in `cq_itemtype` | equipment only |
| bonus | 0 to 12 | the +1 to +12 |
| soul | 0 to 9 | the soul level |
| gem1, gem2 | 0, 1, or a gem's item number | 0 no socket, 1 an open socket, 1038000 to 1038290 the gem in it |
| fire, water, earth, wind | 0 to 255 | the elemental attack |

Example: `/awarditem 410023 12 9 1038290 1` gives the weapon 410023 with +12, soul 9, a Super Sapphire and an open socket. To find numbers:
`SELECT id, name FROM cq_itemtype WHERE name LIKE '%Sapphire%';`

**A eudemon:** give its egg (108 and four more digits, e.g. 1081430), never the eudemon itself (107...): without an egg it arrives empty, at level 0, and cannot be called, as 2008. Four `ERROR` lines in the log come with it.

**`/giveback`.** Moves an item, a eudemon, EPs or gold from whoever has it to its owner's lost-item storage.

1. Write a password into the database. It is good for **one hour**, and it belongs to the game master's **account**:
   `DELETE FROM cq_gmpw WHERE gm_account=<account id>;`
   `INSERT INTO cq_gmpw (gm_account, gm_password, time_stamp, case_num) VALUES (<account id>, 'secret', DATE_FORMAT(NOW(), '%y%m%d%H%i'), 1);`
2. Type `/giveback` and enter the password (at most 15 characters).
3. Fill in the window: a case number of your choice; the kind; the item's or eudemon's id, or the amount; the character id of whoever has it; the character id of the owner.
4. The owner logs in again and collects it from the lost-item storage. Every step is logged in `gmlog\GiveBack_Opt_GM` and `gmlog\GiveBack_Opt_USER`.

Whoever has it is disconnected and locked out for ten minutes. **For gold and EPs, wait until they are offline:** the save when they leave can write the old amount back, as 2008.

### Your character

| command | rank | does |
|---|---|---|
| `/setlev <n>`, `/uplev <n>` | PM | set the level; add levels |
| `/pro <n>` | PM | change the profession (a wrong number breaks the character) |
| `/superman` | PM | 500 more of each attribute |
| `/life [n]`, `/mana` | GM | life (full, or n); full mana |
| `/sp <n>` | PM | stamina |
| `/xp [n]`, `/fullxp` | PM, GM | the XP bar, up to 100 |
| `/Teamxp [n]`, `/fullTeamxp` | PM | the team's XP bar |
| `/GetExp`, `/SetExp <n>` | GM | show; set the experience (`SetExp` is not saved at once) |
| `/AwardExp <n>` | PM | experience, as from a fight |
| `/awardmagic <magic> <levels>` | PM | learn a magic skill |
| `/awardwskill <type> <level>`, `/awardskill <type> <level>` | PM | weapon skill; other skill |
| `/killself`, `/reborn` | GM, PM | die; revive |
| `/attach <state> <power> <seconds> <times>`, `/DetachStatus <state> [id]` | PM | put a state on yourself; take one off |
| `/lifeadjust <id> <n>` | PM | add or take life of a player, monster or eudemon; id 0 is yourself |
| `/SetCrimeStatus` | PM | flash as a criminal for 30 seconds |

### Eudemons

| command | rank | does |
|---|---|---|
| `/SHOW_EUD` | PM | the ids of the eudemons you carry |
| `/eud_setlev <n>`, `/eud_uplev <n>` | PM | set, or raise, the level of those that are called out and alive |
| `/Eud_AwardExp <name> <n>`, `/eud_evolve <name> <level>` | PM | experience; evolution |
| `/eud_awardmagic <magic> <level>`, `/LearnTalent <talent> <place>` | PM | teach a skill; a talent |
| `/eud_rebornlimitadd <id> <n>` | PM | more rebirths |
| `/HATCH_All`, `/eud_boord_size <n>` | PM | hatch every egg in the brood pack; the pack's size |
| `/PreviewExpBall`, `/UseExpBall` | PM | preview, or use, an experience ball (item 500001) you carry |

### Players

| command | rank | does |
|---|---|---|
| `/kickout <name>` | GM | disconnect a player |
| `/kickoutall` | GM | **stops the server for everyone**, as the console's |
| `/DisableTalk <name>` | GM | the player's chat is dropped without a word |
| `/setmaxplayer <n>`, `/kickoutcheat <n>` | PM | as the console's |
| `/cheater_check <code>`, `/StartCheckAuthCode` | PM | the cheat check for everyone; the picture test for yourself |
| `/contribution <name>` (`/查询`) | - | the contribution of a member of your legion |

### Legions, families, castles

| command | rank | does |
|---|---|---|
| `/show_syn_info` | GM | your contributions |
| `/syn_destory <legion id>` | PM | **deletes a legion**; it does not ask |
| `/syn_delmember <name>`, `/LeaveSyn` | PM | remove a member (as the leader); leave your legion |
| `/Totem_enable <type>` | PM | open a totem pole of your legion |
| `/Family_level <n>`, `/star_tower <n>` | PM | add to your family's rank, or star tower |
| `/Family_Challenge <map>`, `/Family_CancleOccupy <map>`, `/Family_EnterFight <map>`, `/Family_JudgeVictor` | PM | the family war's steps |
| `/CreateCastle <name>`, `/EnterCastle` | PM | build a castle; enter yours |
| `/PartnerFixedProc <name>` | PM | make a business partnership a year older, so that it counts at once |

### The world and its content

| command | rank | does |
|---|---|---|
| `/broadcast <text>` (`/千里传音 <word>`) | GM | a message to everyone; the Chinese name sends only the first word, as 2008 |
| `/weather <kind>` | GM | `fine`, `rainy`, `snowy`, `sands`, `leaf`, `bamboo`, `flower`, `flying`, `dandelion`, `worm`, `cloudy` |
| `/fireworks`, `/fireworks2 <text>` (`/焰火`, `/焰火2`) | GM | fireworks; the second writes up to 8 letters |
| `/ProcessAction <id>` | PM | run a script (`cq_action`) as yourself |
| `/reloadaction <id>`, `/reloadaction 0` | GM | read one script again; all of them |
| `/reloadmagictype` | PM | read the skill table again |
| `/killmonster <type> <n>` | PM | create and kill monsters, to test their drops |
| `/drop_item <level> <times> [rate]` | PM | simulated drops, written to `drop_item.txt` |
| `/CreateMgcField <type> <magic> <seconds> <power>` | PM | a magic field where you stand; as 2008 it never works (it reads one number too few) |
| `/VTime_Speed <n>`, `/VTime_AddSec <n>`, `/VTime_Time` | PM | the game's own clock: its speed, move it on, show it |
| `/monster_num <spawn id>` | PM | as 2008 its count is wrong: it looks at one monster only |

For testing only (PM): `/talent_hole_test`, `/talent_hatch_test`, `/talent_evolve_test`, `/UpEqLevel`, `/UpEqQuality`, `/UpEqAddition` (chances, written to `gmlog`), `/OpenForge`,
`/CloseForge`, `/auto_pathfind`, `/map_broadcast`, `/md5`, `/setlock`, `/CheckOutAllCard`, `/OfferExpToFriend`, `/Court`, `/GetBattleLevAsTutor`,
`/ErrorUserChangeName`, `/__save_all_info_` (saves everyone now) and `/fileflush` (writes the logs to disk).

## 5. Starting and stopping

Start MariaDB, then `AccountServer.exe`, `MsgServer.exe` (wait for `Init OK`) and `NpcServer.exe`, each from its own folder. Stop them in the reverse order. With players online:

1. Console: `broadcast` a warning, and wait.
2. Console: `kickoutall`.
3. Close NpcServer, then MsgServer (let it finish), then AccountServer.

## 6. Take care

- `/reloadaction 0` and `/reloadmagictype` can crash a running server: only without players.
- `/killmonster`, `/lotterytest` and the test commands with a very large number make the server stand still.
- Item, money, level and legion commands change the database at once, and nothing undoes them.
- A game master's name is all it takes: give `[PM]` only to people you trust with the server.

## 7. Accounts

There is no registration: an account is two rows in the AccountServer's database (`DATABASENAME` in its `config.ini`), a name and a password of 1 to 15 plain characters. The password stands in the table as it is typed.

```sql
INSERT INTO account SET name='somebody', password='secret', sex=0, age=0, phone='', email='', address='', idnumber='';
INSERT INTO point001 SET account_id=LAST_INSERT_ID(), type=1, point=1000, pointtime=0, online=0, licence=0, netbar_ip='', ip_mask='';
```

Playing is free (`FREE_DEBUG=1` in `account.ini`). `netbar_ip` and `ip_mask` must be empty, never NULL.

## 8. VIP

A level per account, 0 (none) to 6, in `account.vip`. Nothing in the game sets it. Set it while the player is offline; it counts from the next login and has no end:
`UPDATE account SET vip=4 WHERE name='<name>';` A number above 6 counts as 6. The extra teaching times follow later: at the first login of a day and at midnight.

| What a level gives | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|---|
| Friends | 50 | 60 | 70 | 80 | 90 | 100 | 100 |
| Contacts | 50 | 80 | 80 | 80 | 100 | 100 | 100 |
| Extra teaching times a day (character level 100 and up) | 0 | 1 | 1 | 1 | 2 | 2 | 3 |
| Candice's talk, a day: 12-star / 6-star / 19-star | 1/2/1 | 2/4/1 | 2/4/1 | 2/4/2 | 2/6/2 | 2/6/2 | 2/6/2 |
| Batch hatching time | 12 h | 6 h | 5 h | 5 h | 4 h | 4 h | 30 s |
| Batch hatchery's places by VIP alone | - | 25 | 25 | 25 | 40 | 40 | 40 |
| The VIP hatcher (3 h); warehouses, stored money, points and Candice's window from afar; a full server; a free pigeon a day (character level 70 and up) | - | yes | yes | yes | yes | yes | yes |
| Repairs from afar; no limit on refined Exp Balls and on words to strangers; the instant lottery; the daily crystal | - | - | - | - | yes | yes | yes |
| Any hatcher from afar; an eudemon warehouse of one's own; 5% more Exp; one revival on the spot in the PK tournament | - | - | - | - | - | yes | yes |
| A SpecialExpBall a day | - | - | - | - | - | - | yes |

If the AccountServer's log says that a VIP level was "not read, taken as 0", the table `account` has no column `vip`.
