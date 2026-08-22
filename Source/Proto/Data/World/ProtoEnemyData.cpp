// Sarillo Creative Co.

#include "Data/World/ProtoEnemyData.h"

TArray<FText> UProtoEnemyData::ValidateData() const
{
	TArray<FText> Warnings;

	if (EnemyId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "MissingEnemyId", "EnemyId is not set."));
	}

	if (EnemyType == EProtoEnemyType::None || EnemyType == EProtoEnemyType::All)
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "InvalidEnemyType", "EnemyType must be NonPlayer or Creature."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "MissingDisplayName", "DisplayName is empty."));
	}

	return Warnings;
}
