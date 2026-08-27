// Sarillo Creative Co.


#include "ProtoCompassComponent.h"

#include "AIController.h"
#include "Characters/Creature/ProtoCreature.h"
#include "Characters/NonPlayer/ProtoNonPlayer.h"
#include "Characters/NonPlayer/Core/ProtoNonPlayerController.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "Kismet/GameplayStatics.h"

UProtoCompassComponent::UProtoCompassComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoCompassComponent::AddOrUpdateCompassMarker(FName MarkerId, FVector WorldLocation, FLinearColor MarkerColor)
{
	if (MarkerId.IsNone())
	{
		return;
	}

	for (FProtoCompassMarker& CompassMarker : CompassMarkers)
	{
		if (CompassMarker.MarkerId == MarkerId)
		{
			CompassMarker.WorldLocation = WorldLocation;
			CompassMarker.MarkerColor = MarkerColor;
			CompassMarker.bEnabled = true;
			return;
		}
	}

	FProtoCompassMarker NewMarker;
	NewMarker.MarkerId = MarkerId;
	NewMarker.WorldLocation = WorldLocation;
	NewMarker.MarkerColor = MarkerColor;
	CompassMarkers.Add(NewMarker);
}

void UProtoCompassComponent::RemoveCompassMarker(FName MarkerId)
{
	CompassMarkers.RemoveAll([MarkerId](const FProtoCompassMarker& CompassMarker)
	{
		return CompassMarker.MarkerId == MarkerId;
	});
}

void UProtoCompassComponent::ClearCompassMarkers()
{
	CompassMarkers.Reset();
}

void UProtoCompassComponent::SetHostileCompassRangeModifier(float NewRangeModifier)
{
	HostileRangeModifier = NewRangeModifier;
}

void UProtoCompassComponent::AddHostileCompassRangeModifier(float RangeModifierDelta)
{
	HostileRangeModifier += RangeModifierDelta;
}

float UProtoCompassComponent::GetHostileDetectionRange() const
{
	float DetectionRange = BaseHostileDetectionRange + HostileRangeModifier;

	const AProtoPlayer* Player = GetOwningProtoPlayer();
	const AProtoPlayerState* PlayerState = IsValid(Player) ? Player->GetPlayerState<AProtoPlayerState>() : nullptr;
	if (IsValid(PlayerState))
	{
		if (const UProtoHumanComponent* HumanComponent = PlayerState->GetHumanComponent())
		{
			DetectionRange += HumanComponent->GetEffectiveValue(EProtoHumanAttribute::Nerve) * HostileDetectionRangeBonusPerNerve;
		}

		if (IsValid(HostileDetectionTalent))
		{
			if (const UProtoTalentComponent* TalentComponent = PlayerState->GetTalentComponent())
			{
				DetectionRange += TalentComponent->GetTalentValue(HostileDetectionTalent) * HostileDetectionRangeBonusPerTalentPoint;
			}
		}
	}

	return FMath::Max(0.f, DetectionRange);
}

TArray<FProtoCompassMarkerViewData> UProtoCompassComponent::BuildCompassMarkerViewData() const
{
	TArray<FProtoCompassMarkerViewData> MarkerViewData;

	const AProtoPlayer* Player = GetOwningProtoPlayer();
	if (!IsValid(Player))
	{
		return MarkerViewData;
	}

	for (const FProtoCompassMarker& CompassMarker : CompassMarkers)
	{
		if (!CompassMarker.bEnabled)
		{
			continue;
		}

		const float Distance = FVector::Dist(Player->GetActorLocation(), CompassMarker.WorldLocation);
		FProtoCompassMarkerViewData ViewData;
		if (MakeMarkerViewData(
			Player,
			CompassMarker.MarkerId,
			nullptr,
			CompassMarker.WorldLocation,
			EProtoCompassMarkerType::Regular,
			CompassMarker.MarkerColor,
			Distance <= CloseMarkerDistance,
			ViewData))
		{
			MarkerViewData.Add(ViewData);
		}
	}

	const float HostileDetectionRange = GetHostileDetectionRange();
	if (HostileDetectionRange <= 0.f || !GetWorld())
	{
		return MarkerViewData;
	}

	TArray<AActor*> Characters;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AProtoCharacter::StaticClass(), Characters);
	for (AActor* CandidateActor : Characters)
	{
		AProtoCharacter* CandidateCharacter = Cast<AProtoCharacter>(CandidateActor);
		if (!IsValid(CandidateCharacter) || CandidateCharacter == Player || CandidateCharacter->IsDead())
		{
			continue;
		}

		if (!CandidateCharacter->IsA<AProtoNonPlayer>() && !CandidateCharacter->IsA<AProtoCreature>())
		{
			continue;
		}

		if (!IsActorHostileToPlayer(CandidateCharacter, Player))
		{
			continue;
		}

		const float Distance = FVector::Dist(Player->GetActorLocation(), CandidateCharacter->GetActorLocation());
		if (Distance > HostileDetectionRange)
		{
			continue;
		}

		FProtoCompassMarkerViewData ViewData;
		if (MakeMarkerViewData(
			Player,
			NAME_None,
			CandidateCharacter,
			CandidateCharacter->GetActorLocation(),
			EProtoCompassMarkerType::Hostile,
			HostileMarkerColor,
			false,
			ViewData))
		{
			MarkerViewData.Add(ViewData);
		}
	}

	return MarkerViewData;
}

AProtoPlayer* UProtoCompassComponent::GetOwningProtoPlayer() const
{
	return Cast<AProtoPlayer>(GetOwner());
}

bool UProtoCompassComponent::IsActorHostileToPlayer(AActor* CandidateActor, const AProtoPlayer* Player) const
{
	if (!IsValid(CandidateActor) || !IsValid(Player))
	{
		return false;
	}

	const APawn* CandidatePawn = Cast<APawn>(CandidateActor);
	const AProtoNonPlayerController* NonPlayerController = CandidatePawn
		? Cast<AProtoNonPlayerController>(CandidatePawn->GetController())
		: nullptr;
	return IsValid(NonPlayerController) && NonPlayerController->ShouldAttackActor(const_cast<AProtoPlayer*>(Player));
}

bool UProtoCompassComponent::MakeMarkerViewData(
	const AProtoPlayer* Player,
	FName MarkerId,
	AActor* SourceActor,
	const FVector& MarkerLocation,
	EProtoCompassMarkerType MarkerType,
	FLinearColor MarkerColor,
	bool bBlink,
	FProtoCompassMarkerViewData& OutViewData) const
{
	if (!IsValid(Player) || CompassHalfAngle <= 0.f)
	{
		return false;
	}

	const FVector DirectionToMarker = MarkerLocation - Player->GetActorLocation();
	if (DirectionToMarker.IsNearlyZero())
	{
		return false;
	}

	const float MarkerYaw = DirectionToMarker.Rotation().Yaw;
	const float PlayerYaw = Player->GetActorRotation().Yaw;
	const float DeltaYaw = FMath::FindDeltaAngleDegrees(PlayerYaw, MarkerYaw);
	if (FMath::Abs(DeltaYaw) > CompassHalfAngle)
	{
		return false;
	}

	OutViewData.MarkerType = MarkerType;
	OutViewData.MarkerId = MarkerId;
	OutViewData.SourceActor = SourceActor;
	OutViewData.WorldLocation = MarkerLocation;
	OutViewData.Distance = DirectionToMarker.Length();
	OutViewData.NormalizedOffset = FMath::Clamp(DeltaYaw / CompassHalfAngle, -1.f, 1.f);
	OutViewData.MarkerColor = MarkerColor;
	OutViewData.bBlink = bBlink;
	return true;
}
