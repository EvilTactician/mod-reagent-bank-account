// SPDX-License-Identifier: AGPL-3.0-or-later
#ifndef AZEROTHCORE_REAGENTBANKAPI_H
#define AZEROTHCORE_REAGENTBANKAPI_H

#include "Define.h"

class Player;

// For other modules. Include it with __has_include("ReagentBankApi.h") so they still build
// without the reagent bank. Both answer 0 when the player can't use the bank.
namespace ReagentBankApi
{
    // How many of an item the player's bank holds
    uint32 GetStoredAmount(Player const* player, uint32 itemEntry);

    // Takes up to amount of an item out of the player's bank, without putting it in the bags
    // (the caller uses it up). Returns how many it took.
    uint32 TakeStored(Player* player, uint32 itemEntry, uint32 amount);
}

#endif // AZEROTHCORE_REAGENTBANKAPI_H
