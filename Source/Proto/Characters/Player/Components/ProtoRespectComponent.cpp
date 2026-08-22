// Sarillo Creative Co.

#include "Characters/Player/Components/ProtoRespectComponent.h"

UProtoRespectComponent::UProtoRespectComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoRespectComponent::BeginPlay()
{
	Super::BeginPlay();
	OnRespectChanged.Broadcast(Respect);
}

EProtoRespectStanding UProtoRespectComponent::GetStanding() const
{
	return GetStandingForRespect(Respect);
}

EProtoRespectStanding UProtoRespectComponent::GetStandingForRespect(int32 RespectValue)
{
	if (RespectValue <= -750)
	{
		return EProtoRespectStanding::Evil;
	}

	if (RespectValue <= -250)
	{
		return EProtoRespectStanding::Low;
	}

	if (RespectValue >= 750)
	{
		return EProtoRespectStanding::Utmost;
	}

	if (RespectValue >= 250)
	{
		return EProtoRespectStanding::High;
	}

	return EProtoRespectStanding::Neutral;
}

FText UProtoRespectComponent::GetStandingText(EProtoRespectStanding Standing)
{
	switch (Standing)
	{
	case EProtoRespectStanding::Evil:
		return NSLOCTEXT("ProtoRespect", "StandingEvil", "Evil");
	case EProtoRespectStanding::Low:
		return NSLOCTEXT("ProtoRespect", "StandingLow", "Low");
	case EProtoRespectStanding::High:
		return NSLOCTEXT("ProtoRespect", "StandingHigh", "High");
	case EProtoRespectStanding::Utmost:
		return NSLOCTEXT("ProtoRespect", "StandingUtmost", "Utmost");
	case EProtoRespectStanding::Neutral:
	default:
		return NSLOCTEXT("ProtoRespect", "StandingNeutral", "Neutral");
	}
}

void UProtoRespectComponent::SetRespect(int32 NewRespect)
{
	const int32 ClampedRespect = FMath::Clamp(NewRespect, -1000, 1000);
	if (Respect == ClampedRespect)
	{
		return;
	}

	Respect = ClampedRespect;
	OnRespectChanged.Broadcast(Respect);
}

void UProtoRespectComponent::AddRespect(int32 RespectDelta)
{
	if (RespectDelta == 0)
	{
		return;
	}

	SetRespect(Respect + RespectDelta);
}

FProtoSavedRespectState UProtoRespectComponent::MakeSaveData() const
{
	FProtoSavedRespectState SaveData;
	SaveData.Respect = Respect;
	return SaveData;
}

void UProtoRespectComponent::ApplySaveData(const FProtoSavedRespectState& SaveData)
{
	Respect = FMath::Clamp(SaveData.Respect, -1000, 1000);
	OnRespectChanged.Broadcast(Respect);
}
