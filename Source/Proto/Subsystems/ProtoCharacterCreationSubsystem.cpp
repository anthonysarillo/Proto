// Sarillo Creative Co.

#include "Subsystems/ProtoCharacterCreationSubsystem.h"

void UProtoCharacterCreationSubsystem::SetPendingCharacterCreationData(const FProtoCharacterCreationData& NewCharacterCreationData)
{
	PendingCharacterCreationData = NewCharacterCreationData;
	if (PendingCharacterCreationData.CharacterId.IsEmpty())
	{
		PendingCharacterCreationData.CharacterId = BuildCharacterIdFromName(PendingCharacterCreationData.CharacterName);
	}

	bHasPendingCharacterCreationData = true;
}

bool UProtoCharacterCreationSubsystem::ConsumePendingCharacterCreationData(FProtoCharacterCreationData& OutCharacterCreationData)
{
	if (!bHasPendingCharacterCreationData)
	{
		return false;
	}

	OutCharacterCreationData = PendingCharacterCreationData;
	PendingCharacterCreationData = FProtoCharacterCreationData();
	bHasPendingCharacterCreationData = false;
	return true;
}

FString UProtoCharacterCreationSubsystem::BuildCharacterIdFromName(const FString& CharacterName)
{
	FString CleanName = CharacterName;
	CleanName.TrimStartAndEndInline();
	if (CleanName.IsEmpty())
	{
		CleanName = TEXT("Player");
	}

	for (TCHAR& Character : CleanName)
	{
		if (!FChar::IsAlnum(Character))
		{
			Character = TEXT('_');
		}
	}

	return FString::Printf(TEXT("%s_%s"), *CleanName, *FGuid::NewGuid().ToString(EGuidFormats::Short));
}
