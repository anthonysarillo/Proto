// Sarillo Creative Co.


#include "ProtoCompassComponent.h"

#include "AIController.h"
#include "Characters/Creature/ProtoCreature.h"
#include "Characters/NonPlayer/ProtoNonPlayer.h"
#include "Characters/NonPlayer/Core/ProtoNonPlayerController.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/Components/ProtoLocationComponent.h"
#include "Characters/Player/Components/ProtoQuestComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/Locations/ProtoLocationData.h"
#include "World/Compass/ProtoCompassMarkerComponent.h"
#include "World/Items/ProtoWorldItem.h"
#include "World/Locations/ProtoLocationTrigger.h"
#include "World/Quests/ProtoQuestEventTrigger.h"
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
			CompassMarker.SourceActor = nullptr;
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

void UProtoCompassComponent::AddOrUpdateCompassActorMarker(FName MarkerId, AActor* SourceActor, FLinearColor MarkerColor)
{
	if (!IsValid(SourceActor))
	{
		return;
	}

	const FName ResolvedMarkerId = MarkerId.IsNone() ? SourceActor->GetFName() : MarkerId;
	if (ResolvedMarkerId.IsNone())
	{
		return;
	}

	for (FProtoCompassMarker& CompassMarker : CompassMarkers)
	{
		if (CompassMarker.MarkerId == ResolvedMarkerId || CompassMarker.SourceActor == SourceActor)
		{
			CompassMarker.MarkerId = ResolvedMarkerId;
			CompassMarker.SourceActor = SourceActor;
			CompassMarker.WorldLocation = SourceActor->GetActorLocation();
			CompassMarker.MarkerColor = MarkerColor;
			CompassMarker.bEnabled = true;
			return;
		}
	}

	FProtoCompassMarker NewMarker;
	NewMarker.MarkerId = ResolvedMarkerId;
	NewMarker.SourceActor = SourceActor;
	NewMarker.WorldLocation = SourceActor->GetActorLocation();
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

void UProtoCompassComponent::RemoveCompassMarkerForActor(AActor* SourceActor)
{
	if (!IsValid(SourceActor))
	{
		return;
	}

	CompassMarkers.RemoveAll([SourceActor](const FProtoCompassMarker& CompassMarker)
	{
		return CompassMarker.SourceActor == SourceActor;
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

	AddCurrentQuestObjectiveMarker(Player, MarkerViewData);
	AddDiscoveredLocationMarkers(Player, MarkerViewData);

	for (const FProtoCompassMarker& CompassMarker : CompassMarkers)
	{
		if (!CompassMarker.bEnabled)
		{
			continue;
		}

		if (CompassMarker.SourceActor && !IsValid(CompassMarker.SourceActor))
		{
			continue;
		}

		const FVector MarkerLocation = IsValid(CompassMarker.SourceActor)
			? CompassMarker.SourceActor->GetActorLocation()
			: CompassMarker.WorldLocation;
		const float Distance = FVector::Dist(Player->GetActorLocation(), MarkerLocation);
		FProtoCompassMarkerViewData ViewData;
		if (MakeMarkerViewData(
			Player,
			CompassMarker.MarkerId,
			CompassMarker.SourceActor,
			MarkerLocation,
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

void UProtoCompassComponent::AddCurrentQuestObjectiveMarker(const AProtoPlayer* Player, TArray<FProtoCompassMarkerViewData>& MarkerViewData) const
{
	if (!bShowCurrentQuestObjectiveMarker || !IsValid(Player) || !GetWorld())
	{
		return;
	}

	const UProtoQuestComponent* QuestComponent = Player->GetQuestComponent();
	if (!IsValid(QuestComponent))
	{
		return;
	}

	const FProtoActiveQuest CurrentQuest = QuestComponent->GetCurrentQuest();
	const UProtoQuestData* CurrentQuestData = CurrentQuest.QuestData;
	if (!IsValid(CurrentQuestData) || CurrentQuest.Status != EProtoQuestRuntimeStatus::Active)
	{
		return;
	}

	const FProtoQuestStage* CurrentStage = CurrentQuestData->FindStageByNumber(CurrentQuest.CurrentStageNumber);
	if (!CurrentStage || !CurrentStage->CompletionEventTag.IsValid())
	{
		return;
	}

	TArray<AActor*> QuestTriggers;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AProtoQuestEventTrigger::StaticClass(), QuestTriggers);
	for (AActor* TriggerActor : QuestTriggers)
	{
		AProtoQuestEventTrigger* QuestTrigger = Cast<AProtoQuestEventTrigger>(TriggerActor);
		if (!IsValid(QuestTrigger) || QuestTrigger->HasTriggered())
		{
			continue;
		}

		if (QuestTrigger->GetQuestEventTag() != CurrentStage->CompletionEventTag)
		{
			continue;
		}

		const UProtoQuestData* TriggerQuestToAdvance = QuestTrigger->GetQuestToAdvance();
		if (IsValid(TriggerQuestToAdvance) && TriggerQuestToAdvance != CurrentQuestData)
		{
			continue;
		}

		const float Distance = FVector::Dist(Player->GetActorLocation(), QuestTrigger->GetActorLocation());
		const UProtoCompassMarkerComponent* TriggerCompassMarker = QuestTrigger->GetCompassMarkerComponent();
		const FLinearColor MarkerColor = IsValid(TriggerCompassMarker)
			? TriggerCompassMarker->GetMarkerColor()
			: CurrentQuestObjectiveMarkerFallbackColor;

		FProtoCompassMarkerViewData ViewData;
		if (MakeMarkerViewData(
			Player,
			FName(TEXT("CurrentQuestObjective")),
			QuestTrigger,
			QuestTrigger->GetActorLocation(),
			EProtoCompassMarkerType::Regular,
			MarkerColor,
			Distance <= CloseMarkerDistance,
			ViewData))
		{
			MarkerViewData.Add(ViewData);
			return;
		}
	}

	TArray<AActor*> WorldItems;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AProtoWorldItem::StaticClass(), WorldItems);
	for (AActor* WorldItemActor : WorldItems)
	{
		AProtoWorldItem* WorldItem = Cast<AProtoWorldItem>(WorldItemActor);
		if (!IsValid(WorldItem))
		{
			continue;
		}

		const UProtoEventData* PickupEventData = WorldItem->GetEventToRecordOnPickup();
		if (!IsValid(PickupEventData) || PickupEventData->EventTag != CurrentStage->CompletionEventTag)
		{
			continue;
		}

		const float Distance = FVector::Dist(Player->GetActorLocation(), WorldItem->GetActorLocation());
		const UProtoCompassMarkerComponent* ItemCompassMarker = WorldItem->GetCompassMarkerComponent();
		const FLinearColor MarkerColor = IsValid(ItemCompassMarker)
			? ItemCompassMarker->GetMarkerColor()
			: CurrentQuestObjectiveMarkerFallbackColor;

		FProtoCompassMarkerViewData ViewData;
		if (MakeMarkerViewData(
			Player,
			FName(TEXT("CurrentQuestObjective")),
			WorldItem,
			WorldItem->GetActorLocation(),
			EProtoCompassMarkerType::Regular,
			MarkerColor,
			Distance <= CloseMarkerDistance,
			ViewData))
		{
			MarkerViewData.Add(ViewData);
			return;
		}
	}
}

void UProtoCompassComponent::AddDiscoveredLocationMarkers(const AProtoPlayer* Player, TArray<FProtoCompassMarkerViewData>& MarkerViewData) const
{
	if (!bShowDiscoveredLocationMarkers || !IsValid(Player) || !GetWorld())
	{
		return;
	}

	const UProtoLocationComponent* LocationComponent = Player->GetLocationComponent();
	if (!IsValid(LocationComponent))
	{
		return;
	}

	TArray<AActor*> LocationTriggers;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AProtoLocationTrigger::StaticClass(), LocationTriggers);
	for (AActor* LocationTriggerActor : LocationTriggers)
	{
		AProtoLocationTrigger* LocationTrigger = Cast<AProtoLocationTrigger>(LocationTriggerActor);
		if (!IsValid(LocationTrigger))
		{
			continue;
		}

		UProtoLocationData* LocationData = LocationTrigger->GetLocationData();
		if (!IsValid(LocationData) || !LocationComponent->IsLocationDiscovered(LocationData))
		{
			continue;
		}

		const float Distance = FVector::Dist(Player->GetActorLocation(), LocationTrigger->GetActorLocation());
		if (DiscoveredLocationMarkerRange > 0.f && Distance > DiscoveredLocationMarkerRange)
		{
			continue;
		}

		const UProtoCompassMarkerComponent* LocationCompassMarker = LocationTrigger->GetCompassMarkerComponent();
		const FLinearColor MarkerColor = IsValid(LocationCompassMarker)
			? LocationCompassMarker->GetMarkerColor()
			: DiscoveredLocationMarkerFallbackColor;

		FProtoCompassMarkerViewData ViewData;
		if (MakeMarkerViewData(
			Player,
			LocationData->LocationId,
			LocationTrigger,
			LocationTrigger->GetActorLocation(),
			EProtoCompassMarkerType::Regular,
			MarkerColor,
			Distance <= CloseMarkerDistance,
			ViewData))
		{
			MarkerViewData.Add(ViewData);
		}
	}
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
