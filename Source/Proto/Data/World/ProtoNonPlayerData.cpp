// Sarillo Creative Co.

#include "Data/World/ProtoNonPlayerData.h"

#include "Contact/ProtoContactableData.h"
#include "Conversation/ProtoConversationData.h"
#include "Data/Appearance/ProtoAppearanceData.h"
#include "Data/Vendors/ProtoVendorData.h"
#include "Data/World/ProtoEnemyData.h"

TArray<FText> UProtoNonPlayerData::ValidateData() const
{
	TArray<FText> Warnings;

	if (NonPlayerId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoNonPlayerData", "MissingNonPlayerId", "NonPlayerId is not set."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoNonPlayerData", "MissingDisplayName", "DisplayName is empty."));
	}

	if (!IsValid(EnemyData))
	{
		Warnings.Add(NSLOCTEXT("ProtoNonPlayerData", "MissingEnemyData", "EnemyData is not set."));
	}

	if (!IsValid(AppearanceData) && (!IsValid(EnemyData) || !IsValid(EnemyData->AppearanceData.Get())))
	{
		Warnings.Add(NSLOCTEXT("ProtoNonPlayerData", "MissingAppearanceData", "AppearanceData is not set and EnemyData has no fallback AppearanceData."));
	}

	if (!IsValid(ContactableData))
	{
		Warnings.Add(NSLOCTEXT("ProtoNonPlayerData", "MissingContactableData", "ContactableData is not set."));
	}

	return Warnings;
}
