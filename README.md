# Treasure

AzerothCore modul, který přidává tři typy truhel s možností plně upravitelného lootu a pohodlné správy pomocí příkazů. Stačí je rozmístit do světa a nechat hráče vydat se na lov pokladů.

An AzerothCore module that introduces three types of treasure chests with fully customizable loot and convenient management through ingame commands. Simply place the chests in the world and let your players begin their treasure hunt.

---

🌍 Vyber jazyk / Choose language:
- [Čeština](https://github.com/BeardBear33/mod-treasure/blob/main/README_CS.md)
- [English](https://github.com/BeardBear33/mod-treasure/blob/main/README_EN.md)

> ⚠️ **Upozornění (CZ):**  
> Před použitím tohoto modulu si **důkladně** přečti soubor [README_CS.md](https://github.com/BeardBear33/mod-treasure/blob/main/README_CS.md).  
> Obsahuje zásadní informace o fungování a omezeních modulu.  

> ⚠️ **Notice (EN):**  
> Before applying this module, make sure to **carefully** read [README_EN.md](https://github.com/BeardBear33/mod-treasure/blob/main/README_EN.md).  
> It contains important information about the module’s behavior and limitations.  

----------------------------------------------------------------------------------------------------------------

🔧 Tento modul je primárně vyvíjen a testován na Ubuntu v kombinaci s:  
[AzerothCore WotLK (Playerbot branch)](https://github.com/liyunfan1223/azerothcore-wotlk/tree/Playerbot)

[mod-playerbots (master branch)](https://github.com/liyunfan1223/mod-playerbots)

🔧 This module is primarily developed and tested on Ubuntu using:  
[AzerothCore WotLK (Playerbot branch)](https://github.com/liyunfan1223/azerothcore-wotlk/tree/Playerbot)

[mod-playerbots (master branch)](https://github.com/liyunfan1223/mod-playerbots)

----------------------------------------------------------------------------------------------------------------

## License
This module is licensed under the [GNU Affero General Public License v3.0](https://github.com/BeardBear33/mod-treasure/blob/main/LICENSE).

## Persistent manual spawns and loot cycles

Manual addition uses the native gameobject create/save/reload lifecycle and a caller-owned world transaction.
The spawn and realm custom record commit together before the object is published. There is no latest-GUID
fallback. Add is restricted to open-world maps and positive cooldowns. A failed map load is reported explicitly;
the committed record remains available for safe reload/inspection rather than creating a duplicate.

The six Treasure templates bind `TreasureChestPersistGO`. First activation durably records one cooldown
before returning loot. Partial reopening retains the same deadline; full looting consumes the chest. Unload or
restart can discard unclaimed loot but cannot start a fresh roll within the saved cooldown. Native respawn
starts the next cycle. Loot probabilities and reward lists are unchanged.

Removal requires a matching Treasure entry, quality, map and position, a loaded object on the operator's map,
and no managed-pool membership. It commits data removal before cleaning runtime/cache/respawn state.
A mismatched custom record is refused; unrelated world objects must never be removed through this command.
The create/save/reload sequence follows AzerothCore `cs_gobject.cpp` (AzerothCore AUTHORS, GPL-2.0-or-later).
