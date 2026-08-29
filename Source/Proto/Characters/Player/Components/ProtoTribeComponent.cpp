// Sarillo Creative Co.

#include "Characters/Player/Components/ProtoTribeComponent.h"

#include "Data/World/ProtoTribeData.h"

UProtoTribeComponent::UProtoTribeComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoTribeComponent::InitializeTribeDependencies(UProtoHonorComponent* NewHonorComponent, UProtoRespectComponent* NewRespectComponent)
{
	HonorComponent = NewHonorComponent;
	RespectComponent = NewRespectComponent;
	KnownTribes.Reset();
	for (const TObjectPtr<UProtoTribeData>& TribeData : DefaultKnownTribes)
	{
		AddKnownTribe(TribeData.Get());
	}
	SortKnownTribes();
}

TArray<UProtoTribeData*> UProtoTribeComponent::GetKnownTribes() const
{
	TArray<UProtoTribeData*> Result;
	for (const TObjectPtr<UProtoTribeData>& TribeData : KnownTribes)
	{
		if (IsValid(TribeData.Get()))
		{
			Result.Add(TribeData.Get());
		}
	}
	return Result;
}

void UProtoTribeComponent::SetKnownTribes(const TArray<UProtoTribeData*>& NewKnownTribes)
{
	KnownTribes.Reset();
	for (UProtoTribeData* TribeData : NewKnownTribes)
	{
		AddKnownTribe(TribeData);
	}
	SortKnownTribes();
}

void UProtoTribeComponent::AddKnownTribe(UProtoTribeData* TribeData)
{
	if (!IsValid(TribeData) || KnownTribes.ContainsByPredicate([TribeData](const TObjectPtr<UProtoTribeData>& KnownTribe)
		{
			return KnownTribe.Get() == TribeData;
		}))
	{
		return;
	}

	KnownTribes.Add(TribeData);
	SortKnownTribes();
}

bool UProtoTribeComponent::IsKnownTribe(const UProtoTribeData* TribeData) const
{
	return IsValid(TribeData) && KnownTribes.ContainsByPredicate([TribeData](const TObjectPtr<UProtoTribeData>& KnownTribe)
	{
		return KnownTribe.Get() == TribeData;
	});
}

bool UProtoTribeComponent::IsAlliedWithTribe(const UProtoTribeData* SourceTribe, const UProtoTribeData* OtherTribe) const
{
	return IsValid(SourceTribe)
		&& IsValid(OtherTribe)
		&& SourceTribe != OtherTribe
		&& SourceTribe->AlliedTribes.ContainsByPredicate([OtherTribe](const TObjectPtr<UProtoTribeData>& AlliedTribe)
		{
			return AlliedTribe.Get() == OtherTribe;
		});
}

bool UProtoTribeComponent::IsHostileToTribe(const UProtoTribeData* SourceTribe, const UProtoTribeData* OtherTribe) const
{
	return IsValid(SourceTribe)
		&& IsValid(OtherTribe)
		&& SourceTribe != OtherTribe
		&& SourceTribe->HostileTribes.ContainsByPredicate([OtherTribe](const TObjectPtr<UProtoTribeData>& HostileTribe)
		{
			return HostileTribe.Get() == OtherTribe;
		});
}

bool UProtoTribeComponent::IsHostileToPlayer(const UProtoTribeData* TribeData) const
{
	if (!IsValid(TribeData))
	{
		return false;
	}

	if (TribeData->DefaultPlayerAttitude == EProtoTribeDefaultAttitude::Hostile)
	{
		return true;
	}

	if (TribeData->DefaultPlayerAttitude == EProtoTribeDefaultAttitude::Friendly)
	{
		return false;
	}

	return GetHonorStandingForTribe(TribeData) == EProtoHonorStanding::Hated
		|| GetRespectStanding() == EProtoRespectStanding::Evil;
}

bool UProtoTribeComponent::ShouldReportCrimeAgainstTribe(const UProtoTribeData* TribeData) const
{
	return IsValid(TribeData) && TribeData->bMembersReportCrimes;
}

bool UProtoTribeComponent::ShouldAnswerCrimeAgainstTribe(const UProtoTribeData* TribeData) const
{
	return IsValid(TribeData) && TribeData->bMembersAnswerCrimes;
}

float UProtoTribeComponent::GetVendorPriceMultiplierForTribe(const UProtoTribeData* TribeData) const
{
	if (!IsValid(TribeData))
	{
		return 1.f;
	}

	switch (GetHonorStandingForTribe(TribeData))
	{
	case EProtoHonorStanding::Loved:
		return FMath::Max(0.01f, TribeData->LovedVendorPriceMultiplier);
	case EProtoHonorStanding::Liked:
		return FMath::Max(0.01f, TribeData->LikedVendorPriceMultiplier);
	case EProtoHonorStanding::Disliked:
		return FMath::Max(0.01f, TribeData->DislikedVendorPriceMultiplier);
	case EProtoHonorStanding::Hated:
		return FMath::Max(0.01f, TribeData->HatedVendorPriceMultiplier);
	case EProtoHonorStanding::Neutral:
	default:
		return FMath::Max(0.01f, TribeData->NeutralVendorPriceMultiplier);
	}
}

EProtoHonorStanding UProtoTribeComponent::GetHonorStandingForTribe(const UProtoTribeData* TribeData) const
{
	return IsValid(HonorComponent)
		? HonorComponent->GetStandingForTribe(TribeData)
		: EProtoHonorStanding::Neutral;
}

EProtoRespectStanding UProtoTribeComponent::GetRespectStanding() const
{
	return IsValid(RespectComponent)
		? RespectComponent->GetStanding()
		: EProtoRespectStanding::Neutral;
}

void UProtoTribeComponent::SortKnownTribes()
{
	KnownTribes.Sort([](const TObjectPtr<UProtoTribeData>& A, const TObjectPtr<UProtoTribeData>& B)
	{
		const UProtoTribeData* TribeA = A.Get();
		const UProtoTribeData* TribeB = B.Get();

		if (!IsValid(TribeA))
		{
			return false;
		}

		if (!IsValid(TribeB))
		{
			return true;
		}

		if (TribeA->SortOrder != TribeB->SortOrder)
		{
			return TribeA->SortOrder < TribeB->SortOrder;
		}

		return TribeA->DisplayName.ToString() < TribeB->DisplayName.ToString();
	});
}
