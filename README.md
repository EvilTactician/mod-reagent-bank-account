# Reagent Bank Account 2.13.11

<div align="center">

![Interface Version](https://img.shields.io/badge/Interface-30300-blue)
![WoW Version](https://img.shields.io/badge/WoW-3.3.5a-orange)
[![Version](https://img.shields.io/badge/Version-2.13.11-green)](https://github.com/EvilTactician/mod-reagent-bank-account)
[![License](https://img.shields.io/badge/License-MIT-yellow)](LICENSE)

**A reagent bank system for AzerothCore with a required WotLK 3.3.5a UI addon.**

</div>

This module adds a server-backed reagent bank for trade goods, gems, and crafting materials. The addon provides the full player-facing interface: browsing stored reagents, depositing, withdrawing, profession prep, and Auction House shopping-list support.

## Screenshots

<img width="1117" height="915" alt="image" src="https://github.com/user-attachments/assets/20920b76-8127-4a69-85bd-f5255e167390" />

<details>
<summary>Click for more Screenshots</summary>
   <img width="1111" height="905" alt="image" src="https://github.com/user-attachments/assets/bf3ece65-12c7-4111-9b3d-8830fd959c9a" />
   <img width="1120" height="919" alt="image" src="https://github.com/user-attachments/assets/64a943ce-069b-4dc6-a2de-0a54cca6b001" />
   <img width="1116" height="915" alt="image" src="https://github.com/user-attachments/assets/283058b4-a4b8-4058-b4a5-9eaa2f1d7601" />
   <img width="1001" height="886" alt="image" src="https://github.com/user-attachments/assets/c38deefa-eede-4cd8-9054-51d695b7dd83" />
</details>

---

## Features

- Stores reagents and crafting materials server-side
- Account-wide or character-wide storage through config
- Required addon UI, no banker NPC needed
- Category browsing for common reagent types
- Deposit all reagents
- Deposit by category
- Search the whole bank from the home screen (at least 3 characters); click a result to withdraw it
- Personal deposit exclusions per character, with a **Deposit Exclusions** button to bank them on demand (see below)
- Blue **Back** buttons: from a category back to the home screen, and from an item back to the category or search results it was opened from
- Escape closes the window, like the default UI's windows
- Withdraw all, category, stack, single item, or exact amount
- Optional deposit preview confirmation
- Reverse last deposit/withdraw transaction
- Sort categories and items by several modes
- Movable, scalable addon window built from the default Blizzard UI, reskinned in DragonUI's retail look when [DragonUI](https://github.com/EvilTactician/wow-addon-DragonUI) is installed
- Periodic auto-deposit timer (default every 300 seconds; paused while a profession window is open, and at the guild house (Guild Island) so the guild garden's seeds and goods stay in your bags)
- Launcher button in the backpack header (DragonUI combined bags, DragonUI backpack sort row, the stock backpack title bar, or Bagnon's title bar); with ArkInventory, AdiBags, OneBag3, Combuctor, ElvUI or Tukui bags it sits above the bag window's top-right corner

### What counts as a reagent

- Trade Goods and Gems that stack
- Quest- and Misc-class items that a profession recipe uses, such as Black Diamond, Shoveltusk Meat and Tough Ram Meat. Each one is filed under the category of the profession that uses it most (cooking items go under Meat). You don't need to know the recipe. Potions, food and other consumables stay in your bags even when a recipe uses them
- Anything that stacks and comes from skinning loot, whatever its item class (Shadowcat Hide, Thick Wolfhide, Frostsaber Leather). Herb-, ore- and engineer-gathered creature loot goes under Herb, Metal & Stone and Parts; everything else goes under Leather. Left out: food, grey vendor trash, soulbound or quest-bound items (the bank is account-wide), and objectives of one-time quests. Repeatable turn-ins such as Unidentified Plant Parts are bankable
- Anything listed in the world table `mod_reagent_bank_account_deposit_inclusions_zz_custom` (`item_entry`, `item_subclass` = bank category). It ships with Dark Iron Residue and Ironfeather
- [mod-guild-garden](https://github.com/EvilTactician/mod-guild-garden)'s seeds, Garden Sap, Compost, Mulches and Sprinklers, in their own **Gardening** category (listed in the inclusions table; the table's category wins for any item it lists)
- Items listed in `mod_reagent_bank_account_deposit_exclusions_zz_custom` are never deposited
- Soulbound and quest-bound items stay in your bags, since the bank can be shared between characters, unless the inclusions table lists them (the archaeology keystones are soulbound). Conjured and timed items always stay in your bags
- Archaeology keystones: the deposit inclusions list all seven mod-archaeology keystones under Other Trade Goods (apply the updated SQL and restart to reload inclusions). ArchaeologyUI has a Bank slot for exact-quantity withdrawals into bags through the existing server command

When a quest in your log asks for an item, deposits leave the amount it needs in your bags and only take what you have beyond that, so auto-deposit cannot take quest items before you turn them in. Quests asking for the same item add up: two that need 20 Runecloth each keep 40. Deposits are refused while a trade window is open, and periodic auto-deposit waits until the trade is closed.

Class spell reagents stay with the classes that need them: if a character has learned a class spell that uses an item as a reagent (Light Feather for a mage's Slow Fall or a priest's Levitate), Deposit All, category deposits and auto-deposit leave it in the bags. Other classes, and characters who haven't learned the spell yet or have a glyph that removes the reagent, bank it as usual. Depositing the item on its own still works for everyone.

### Personal deposit exclusions

Each character has its own list of items that Deposit All, Deposit Category and auto-deposit leave in the bags. Edit it in the addon settings (`/rbank settings`): drop an item on the box, Shift-click an item link into it, or type an item ID. Only items the reagent bank accepts can be added, and the list is kept on the server, so it follows the character to any PC.

**Deposit Exclusions** on the home screen deposits just the items on that list (with a preview when **Preview: On**). It uses the same checks as every other deposit, so it can never put anything in the bank that wouldn't otherwise go there. Depositing a single item from its own screen ignores the list.

---

## Profession Integration

The profession controls live in the profession window itself. With [RetailProfessions](https://github.com/EvilTactician/wow-mod-retail-professions):

- **Create** and **Create All** count the reagent bank and take what your bags are missing out of it before crafting (**Use reagent bank**)
- **Deposit leftovers** puts reagents that came out of the bank and weren't used back when you close the window
- **Add to Shopping List** puts what bags and bank are short of, for the amount you chose, on the AH shopping list
- Each reagent shows what is waiting in the bank

On the Blizzard profession window you get:

- Per-reagent `+N` badges on the recipe's reagent rows showing what is waiting in the bank, green when bags plus bank cover the craft and orange when they do not
- `/rbank craft [count]` withdraws the missing reagents for the selected recipe, `/rbank plan [count]` prints what to withdraw, what to buy and what is running low, and `/rbank autodeposit` turns the leftover deposit on or off
- Periodic auto-deposit pauses while the profession window is open and resumes when you close it
- Note that the UI icon is attached to the outside lower portion of the character frame by default.

Addon authors: a window registered with `RegisterRecipeProvider` supplies the selected recipe and craft count for the withdraw, the shopping list and the leftovers deposit, and brings its own buttons for them.

---

## Auction House Shopping List

ReagentBankUI includes an AH shopping list for missing crafting materials.

You can add items to the AH list from:

- The main reagent item detail screen
- The profession window with **Add to Shopping List** (RetailProfessions)
- The AH list **From Recipe** button
- **Ctrl+Shift-click** any item: in your bags, in Auction House results, or a linked item in chat. A popup asks how many to buy
- Dropping an item from your bags onto the AH list panel beside the Auction House
- Slash commands

Shopping list features:

- Edit item amounts directly in the AH list
- **-** and **+** buttons on each row of the AH panel change the amount by 1, or by a full stack with Shift. Minus stops at 1; Shift-right-click the row to remove an item
- Right-click an item to change its amount, in the main window or the AH panel. Ctrl+Shift-clicking an item already on the list also changes its amount; enter 0 to remove it
- Shift-right-click an item to remove it
- Left-click an item to search for it on the Auction House
- Print the list to chat
- Clear the list
- Shows the amount left to buy, how many you have bought, and current bag count
- Compact AH helper panel opens beside the Auction House frame. Drag it anywhere; it docks beside the Auction House again the next time you open it
- With [RetailAH](https://github.com/EvilTactician/wow-mod-retail-ah), the list lives on its Buy tab instead of the helper panel: what's left to buy, prices, and purchases counted off as you make them (addon authors: `RegisterShoppingListView`)

Buying an item on the list takes it off the list. Each buyout the server accepts subtracts that stack from the amount left and adds it to the bought count. When the amount left reaches zero, the item is removed and the total bought is printed to chat. This works for buyouts from the default Auction House UI and from Auctionator. Plain bids are not counted, since you only get the item if you win the auction later.

### Auctionator

When [Auctionator](https://github.com/buildthehomelab/wow-addon-Auctionator) is loaded:

- Clicking an AH list row searches on Auctionator's **Buy** tab instead of the default Browse tab
- The AH list is mirrored into an Auctionator shopping list named **Reagent Bank**, kept up to date as items are added, bought, or removed
- On Auctionator 3.x, the **Shopping Lists** options page is fixed so its list box no longer stretches over the Delete, Edit and Rename buttons, and the shopping list Edit window can be dragged and has a close button

---

## For other modules

`src/ReagentBankApi.h` lets another module read and use the bank on the server, following its own rules (account-wide or per character, shared banks, Self-Found characters). Include it with `__has_include("ReagentBankApi.h")` so the module still builds without the reagent bank:

- `ReagentBankApi::GetStoredAmount(player, itemEntry)`: how many of an item the player's bank holds
- `ReagentBankApi::TakeStored(player, itemEntry, amount)`: takes up to that many out of the bank and uses them up; returns how many it took

mod-guild-garden uses it to plant seeds, and to fertilise and install sprinklers, straight from the bank.

## Install

### Server

1. Place the module in `modules/mod-reagent-bank-account/`:

   ```bash
   cd modules
   git clone https://github.com/EvilTactician/mod-reagent-bank-account.git
   ```

2. Rebuild the server.
3. Apply the SQL in `data/sql/db-characters/base` and `data/sql/db-world/base` if your server doesn't apply module SQL by itself (`mod_reagent_bank_account`, the personal exclusions table and the deposit inclusions/exclusions tables). The module also creates any missing tables at startup.
4. Copy `conf/mod_reagent_bank_account.conf.dist` to `conf/mod_reagent_bank_account.conf` and adjust it (see Configuration), then start the server.

### Addon

Copy the `ReagentBankUI` folder into the client's `Interface/AddOns/` folder (`Interface/AddOns/ReagentBankUI/ReagentBankUI.toc`). The addon is required: the module has no banker NPC.

## Configuration

The addon sends its commands over AzerothCore's addon channel (`AddonChannel = 1` in `worldserver.conf`, the default), so addons that queue chat messages, such as MultiBot and PlayerbotManager, don't hold them up. If the server doesn't answer there, it uses chat.

Options in `mod_reagent_bank_account.conf`:

| Option | Default | Meaning |
| --- | --- | --- |
| `ReagentBankAccount.Enable` | `1` | Turns on the `.rbank` command API the addon uses. |
| `ReagentBankAccount.AccountWide` | `1` | `1` shares one bank across all characters on an account; `0` gives each character its own. |
| `ReagentBankAccount.AutoMigrate` | `1` | Rewrites stored rows when `AccountWide` changes: character to account sums an account's characters, account to character moves the shared bank to the account's lowest-GUID character. |
| `ReagentBankAccount.MaxItemsPerPage` | `16` | Item rows sent to the addon per category page. Capped at 50. |
| `ReagentBankAccount.EnableSharing` | `0` | Lets players share a bank (account to account with `AccountWide = 1`, character to character with `0`). Members' items merge into the owner's bank on join and stay there if a member leaves. Don't change `AccountWide` once players have set up shares. |
