// Sarillo Creative Co.

#include "Characters/Player/Components/ProtoHonorComponent.h"

#include "Data/World/ProtoTribeData.h"

UProtoHonorComponent::UProtoHonorComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoHonorComponent::BeginPlay()
{
	Super::BeginPlay();
	SortTribes();
	OnHonorChanged.Broadcast();
}

int32 UProtoHonorComponent::GetHonorForTribe(const UProtoTribeData* TribeData) const
{
	const int32 TribeIndex = FindTribeIndex(TribeData);
	return TribeHonors.IsValidIndex(TribeIndex) ? TribeHonors[TribeIndex].Honor : 0;
}

EProtoHonorStanding UProtoHonorComponent::GetStandingForTribe(const UProtoTribeData* TribeData) const
{
	return GetStandingForHonor(GetHonorForTribe(TribeData));
}

EProtoHonorStanding UProtoHonorComponent::GetStandingForHonor(int32 Honor)
{
	if (Honor <= -50)
	{
		return EProtoHonorStanding::Hated;
	}

	if (Honor <= -25)
	{
		return EProtoHonorStanding::Disliked;
	}

	if (Honor >= 50)
	{
		return EProtoHonorStanding::Loved;
	}

	if (Honor >= 25)
	{
		return EProtoHonorStanding::Liked;
	}

	return EProtoHonorStanding::Neutral;
}

FText UProtoHonorComponent::GetStandingText(EProtoHonorStanding Standing)
{
	switch (Standing)
	{
	case EProtoHonorStanding::Hated:
		return NSLOCTEXT("ProtoHonor", "StandingHated", "Hated");
	case EProtoHonorStanding::Disliked:
		return NSLOCTEXT("ProtoHonor", "StandingDisliked", "Disliked");
	case EProtoHonorStanding::Liked:
		return NSLOCTEXT("ProtoHonor", "StandingLiked", "Liked");
	case EProtoHonorStanding::Loved:
		return NSLOCTEXT("ProtoHonor", "StandingLoved", "Loved");
	case EProtoHonorStanding::Neutral:
	default:
		return NSLOCTEXT("ProtoHonor", "StandingNeutral", "Neutral");
	}
}

void UProtoHonorComponent::SetHonorForTribe(UProtoTribeData* TribeData, int32 NewHonor)
{
	if (!IsValid(TribeData))
	{
		return;
	}

	FProtoTribeHonorState& HonorState = FindOrAddTribe(TribeData);
	const int32 ClampedHonor = FMath::Clamp(NewHonor, -100, 100);
	if (HonorState.Honor == ClampedHonor)
	{
		return;
	}

	HonorState.Honor = ClampedHonor;
	OnTribeHonorChanged.Broadcast(TribeData, HonorState.Honor);
	OnHonorChanged.Broadcast();
}

void UProtoHonorComponent::AddHonorForTribe(UProtoTribeData* TribeData, int32 HonorDelta)
{
	if (!IsValid(TribeData) || HonorDelta == 0)
	{
		return;
	}

	SetHonorForTribe(TribeData, GetHonorForTribe(TribeData) + HonorDelta);
}

FProtoSavedHonorState UProtoHonorComponent::MakeSaveData() const
{
	FProtoSavedHonorState SaveData;

	for (const FProtoTribeHonorState& HonorState : TribeHonors)
	{
		if (!IsValid(HonorState.TribeData))
		{
			continue;
		}

		FProtoSavedTribeHonorValue SavedHonor;
		SavedHonor.TribeData = HonorState.TribeData;
		SavedHonor.Honor = HonorState.Honor;
		SaveData.Tribes.Add(SavedHonor);
	}

	return SaveData;
}

void UProtoHonorComponent::ApplySaveData(const FProtoSavedHonorState& SaveData)
{
	for (FProtoTribeHonorState& HonorState : TribeHonors)
	{
		HonorState.Honor = 0;
	}

	for (const FProtoSavedTribeHonorValue& SavedHonor : SaveData.Tribes)
	{
		UProtoTribeData* TribeData = SavedHonor.TribeData.LoadSynchronous();
		if (!IsValid(TribeData))
		{
			continue;
		}

		FProtoTribeHonorState& HonorState = FindOrAddTribe(TribeData);
		HonorState.Honor = FMath::Clamp(SavedHonor.Honor, -100, 100);
	}

	SortTribes();
	OnHonorChanged.Broadcast();
}

void UProtoHonorComponent::SortTribes()
{
	TribeHonors.Sort([](const FProtoTribeHonorState& A, const FProtoTribeHonorState& B)
	{
		const int32 SortA = IsValid(A.TribeData) ? A.TribeData->SortOrder : MAX_int32;
		const int32 SortB = IsValid(B.TribeData) ? B.TribeData->SortOrder : MAX_int32;
		if (SortA != SortB)
		{
			return SortA < SortB;
		}

		const FString NameA = IsValid(A.TribeData) ? A.TribeData->DisplayName.ToString() : FString();
		const FString NameB = IsValid(B.TribeData) ? B.TribeData->DisplayName.ToString() : FString();
		return NameA < NameB;
	});
}

int32 UProtoHonorComponent::FindTribeIndex(const UProtoTribeData* TribeData) const
{
	if (!IsValid(TribeData))
	{
		return INDEX_NONE;
	}

	return TribeHonors.IndexOfByPredicate([TribeData](const FProtoTribeHonorState& HonorState)
	{
		return HonorState.TribeData == TribeData;
	});
}

FProtoTribeHonorState& UProtoHonorComponent::FindOrAddTribe(UProtoTribeData* TribeData)
{
	const int32 ExistingIndex = FindTribeIndex(TribeData);
	if (TribeHonors.IsValidIndex(ExistingIndex))
	{
		return TribeHonors[ExistingIndex];
	}

	FProtoTribeHonorState& NewHonorState = TribeHonors.AddDefaulted_GetRef();
	NewHonorState.TribeData = TribeData;
	NewHonorState.Honor = 0;
	SortTribes();
	return NewHonorState;
}
