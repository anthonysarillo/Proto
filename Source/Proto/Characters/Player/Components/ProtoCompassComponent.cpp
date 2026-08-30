// Sarillo Creative Co.


#include "ProtoCompassComponent.h"

#include "AIController.h"
#include "Characters/ProtoCharacter.h"
#include "Characters/Components/ProtoBehaviorComponent.h"
#include "Characters/Creature/ProtoCreature.h"
#include "Characters/NonPlayer/ProtoNonPlayer.h"
#include "Characters/NonPlayer/Core/ProtoNonPlayerController.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/Components/ProtoLocationComponent.h"
#include "Characters/Player/Components/ProtoQuestComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Characters/Player/Components/ProtoTribeComponent.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/Locations/ProtoLocationData.h"
#include "Data/World/ProtoEnemyData.h"
#include "Data/World/ProtoTribeData.h"
#include "World/Compass/ProtoCompassMarkerComponent.h"
#include "World/Items/ProtoWorldItem.h"
#include "World/Locations/ProtoLocationTrigger.h"
#include "World/Quests/ProtoQuestEventTrigger.h"
#include "Kismet/GameplayStatics.h"
#include "Subsystems/ProtoWorldRegistrySubsystem.h"

namespace
{
const UProtoEnemyData* GetCharacterEnemyData(const AProtoCharacter* Character)
{
	return IsValid(Character) ? Character->GetCombatEnemyData() : nullptr;
}

const UProtoTribeData* ResolveCharacterTribeData(const AProtoCharacter* Character, const UProtoTribeComponent* PlayerTribeComponent)
{
	const UProtoEnemyData* EnemyData = GetCharacterEnemyData(Character);
	if (!IsValid(EnemyData))
	{
		return nullptr;
	}

	if (IsValid(EnemyData->TribeData.Get()))
	{
		return EnemyData->TribeData.Get();
	}

	if (!EnemyData->TribeTag.IsValid() || !IsValid(PlayerTribeComponent))
	{
		return nullptr;
	}

	for (const UProtoTribeData* KnownTribe : PlayerTribeComponent->GetKnownTribes())
	{
		if (IsValid(KnownTribe) && KnownTribe->TribeTag == EnemyData->TribeTag)
		{
			return KnownTribe;
		}
	}

	return nullptr;
}
}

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
	AddPlayerMapMarkers(Player, MarkerViewData);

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

		if (CompassMarker.SourceActor
			&& (CompassMarker.SourceActor->IsA<AProtoNonPlayer>() || CompassMarker.SourceActor->IsA<AProtoCreature>()))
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
			true,
			Distance <= CloseMarkerDistance,
			ViewData))
		{
			MarkerViewData.Add(ViewData);
		}
	}

	AddCharacterMarkers(Player, MarkerViewData);

	return MarkerViewData;
}

AProtoPlayer* UProtoCompassComponent::GetOwningProtoPlayer() const
{
	return Cast<AProtoPlayer>(GetOwner());
}

bool UProtoCompassComponent::IsActorActivelyTargetingPlayer(AActor* CandidateActor, const AProtoPlayer* Player) const
{
	if (!IsValid(CandidateActor) || !IsValid(Player))
	{
		return false;
	}

	const APawn* CandidatePawn = Cast<APawn>(CandidateActor);
	const AProtoNonPlayerController* NonPlayerController = CandidatePawn
		? Cast<AProtoNonPlayerController>(CandidatePawn->GetController())
		: nullptr;
	return IsValid(NonPlayerController) && NonPlayerController->GetCurrentBehaviorTarget() == Player;
}

bool UProtoCompassComponent::IsActorHostileToPlayer(AActor* CandidateActor, const AProtoPlayer* Player) const
{
	if (!IsValid(CandidateActor) || !IsValid(Player))
	{
		return false;
	}

	if (IsActorActivelyTargetingPlayer(CandidateActor, Player))
	{
		return true;
	}

	const AProtoCharacter* CandidateCharacter = Cast<AProtoCharacter>(CandidateActor);
	const UProtoBehaviorComponent* CandidateBehavior = IsValid(CandidateCharacter)
		? CandidateCharacter->GetBehaviorComponent()
		: nullptr;
	if (bTreatVeryAggressiveCharactersAsHostileMarkers
		&& IsValid(CandidateBehavior)
		&& CandidateBehavior->IsVeryAggressiveOrWorse())
	{
		return true;
	}

	const AProtoPlayerState* PlayerState = Player->GetPlayerState<AProtoPlayerState>();
	const UProtoTribeComponent* PlayerTribeComponent = IsValid(PlayerState)
		? PlayerState->GetTribeComponent()
		: nullptr;
	const UProtoTribeData* CandidateTribe = ResolveCharacterTribeData(CandidateCharacter, PlayerTribeComponent);
	if (IsValid(CandidateTribe) && CandidateTribe->DefaultPlayerAttitude == EProtoTribeDefaultAttitude::Hostile)
	{
		return true;
	}

	if (IsValid(PlayerTribeComponent) && IsValid(CandidateTribe) && PlayerTribeComponent->IsHostileToPlayer(CandidateTribe))
	{
		return true;
	}

	const APawn* CandidatePawn = Cast<APawn>(CandidateActor);
	const AProtoNonPlayerController* NonPlayerController = CandidatePawn
		? Cast<AProtoNonPlayerController>(CandidatePawn->GetController())
		: nullptr;
	return IsValid(NonPlayerController) && NonPlayerController->ShouldAttackActor(const_cast<AProtoPlayer*>(Player));
}

void UProtoCompassComponent::AddCharacterMarkers(const AProtoPlayer* Player, TArray<FProtoCompassMarkerViewData>& MarkerViewData) const
{
	if (!IsValid(Player))
	{
		return;
	}

	UProtoWorldRegistrySubsystem* RegistrySubsystem = GetWorld() ? GetWorld()->GetSubsystem<UProtoWorldRegistrySubsystem>() : nullptr;
	if (!IsValid(RegistrySubsystem))
	{
		return;
	}

	const float HostileDetectionRange = GetHostileDetectionRange();

	for (AProtoCharacter* CandidateCharacter : RegistrySubsystem->GetRegisteredCharacters())
	{
		if (!IsValid(CandidateCharacter) || CandidateCharacter == Player || CandidateCharacter->IsDead())
		{
			continue;
		}

		if (!CandidateCharacter->IsA<AProtoNonPlayer>() && !CandidateCharacter->IsA<AProtoCreature>())
		{
			continue;
		}

		const float Distance = FVector::Dist(Player->GetActorLocation(), CandidateCharacter->GetActorLocation());
		const bool bHostileToPlayer = IsActorHostileToPlayer(CandidateCharacter, Player);
		const float AcquisitionRange = bHostileToPlayer ? HostileDetectionRange : FriendlyCharacterMarkerRange;
		if (AcquisitionRange <= 0.f || Distance > AcquisitionRange)
		{
			continue;
		}

		if (!bHostileToPlayer && !bShowFriendlyCharacterMarkers)
		{
			continue;
		}

		const EProtoCompassMarkerType MarkerType = bHostileToPlayer
			? EProtoCompassMarkerType::Hostile
			: EProtoCompassMarkerType::Friendly;
		const UProtoCompassMarkerComponent* CharacterCompassMarker = CandidateCharacter->FindComponentByClass<UProtoCompassMarkerComponent>();
		const FLinearColor MarkerColor = bHostileToPlayer
			? HostileMarkerColor
			: IsValid(CharacterCompassMarker)
				? CharacterCompassMarker->GetMarkerColor()
				: FLinearColor::White;
		const bool bUseMarkerColor = bHostileToPlayer || IsValid(CharacterCompassMarker);

		if (bLogCharacterMarkers)
		{
			const APawn* CandidatePawn = Cast<APawn>(CandidateCharacter);
			const AProtoNonPlayerController* CandidateController = CandidatePawn
				? Cast<AProtoNonPlayerController>(CandidatePawn->GetController())
				: nullptr;
			UE_LOG(LogTemp, Log, TEXT("Compass character marker: Actor=%s Type=%s Distance=%.1f Range=%.1f Color=%s ActiveTargetingPlayer=%s."),
				*GetNameSafe(CandidateCharacter),
				bHostileToPlayer ? TEXT("Hostile") : TEXT("Friendly"),
				Distance,
				AcquisitionRange,
				*MarkerColor.ToString(),
				IsActorActivelyTargetingPlayer(CandidateCharacter, Player) ? TEXT("true") : TEXT("false"));
			if (IsValid(CandidateController))
			{
				UE_LOG(LogTemp, Log, TEXT("Compass marker controller state: Actor=%s State=%d CurrentTarget=%s."),
					*GetNameSafe(CandidateCharacter),
					static_cast<int32>(CandidateController->GetBehaviorState()),
					*GetNameSafe(CandidateController->GetCurrentBehaviorTarget()));
			}
		}

		FProtoCompassMarkerViewData ViewData;
		if (MakeMarkerViewData(
			Player,
			CandidateCharacter->GetFName(),
			CandidateCharacter,
			CandidateCharacter->GetActorLocation(),
			MarkerType,
			MarkerColor,
			bUseMarkerColor,
			false,
			ViewData))
		{
			MarkerViewData.Add(ViewData);
		}
	}
}

void UProtoCompassComponent::AddCurrentQuestObjectiveMarker(const AProtoPlayer* Player, TArray<FProtoCompassMarkerViewData>& MarkerViewData) const
{
	UProtoWorldRegistrySubsystem* RegistrySubsystem = GetWorld() ? GetWorld()->GetSubsystem<UProtoWorldRegistrySubsystem>() : nullptr;
	if (!bShowCurrentQuestObjectiveMarker || !IsValid(Player) || !IsValid(RegistrySubsystem))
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

	for (AProtoQuestEventTrigger* QuestTrigger : RegistrySubsystem->GetRegisteredQuestEventTriggers())
	{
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
			: FLinearColor::White;

		FProtoCompassMarkerViewData ViewData;
		if (MakeMarkerViewData(
			Player,
			FName(TEXT("CurrentQuestObjective")),
			QuestTrigger,
			QuestTrigger->GetActorLocation(),
			EProtoCompassMarkerType::Regular,
			MarkerColor,
			IsValid(TriggerCompassMarker),
			Distance <= CloseMarkerDistance,
			ViewData))
		{
			MarkerViewData.Add(ViewData);
			return;
		}
	}

	for (AProtoWorldItem* WorldItem : RegistrySubsystem->GetRegisteredWorldItems())
	{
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
			: FLinearColor::White;

		FProtoCompassMarkerViewData ViewData;
		if (MakeMarkerViewData(
			Player,
			FName(TEXT("CurrentQuestObjective")),
			WorldItem,
			WorldItem->GetActorLocation(),
			EProtoCompassMarkerType::Regular,
			MarkerColor,
			IsValid(ItemCompassMarker),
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
	UProtoWorldRegistrySubsystem* RegistrySubsystem = GetWorld() ? GetWorld()->GetSubsystem<UProtoWorldRegistrySubsystem>() : nullptr;
	if ((!bShowDiscoveredLocationMarkers && !bShowUndiscoveredLocationMarkers) || !IsValid(Player) || !IsValid(RegistrySubsystem))
	{
		return;
	}

	const UProtoLocationComponent* LocationComponent = Player->GetLocationComponent();
	if (!IsValid(LocationComponent))
	{
		return;
	}

	for (AProtoLocationTrigger* LocationTrigger : RegistrySubsystem->GetRegisteredLocationTriggers())
	{
		if (!IsValid(LocationTrigger))
		{
			continue;
		}

		UProtoLocationData* LocationData = LocationTrigger->GetLocationData();
		if (!IsValid(LocationData))
		{
			continue;
		}

		const float Distance = FVector::Dist(Player->GetActorLocation(), LocationTrigger->GetActorLocation());
		const bool bDiscovered = LocationComponent->IsLocationDiscovered(LocationData);
		if (bDiscovered && !bShowDiscoveredLocationMarkers)
		{
			continue;
		}

		if (!bDiscovered && !bShowUndiscoveredLocationMarkers)
		{
			continue;
		}

		const float LocationMarkerRange = bDiscovered ? DiscoveredLocationMarkerRange : UndiscoveredLocationMarkerRange;
		if (LocationMarkerRange > 0.f && Distance > LocationMarkerRange)
		{
			continue;
		}

		FProtoCompassMarkerViewData ViewData;
		if (MakeMarkerViewData(
			Player,
			LocationData->LocationId,
			LocationTrigger,
			LocationTrigger->GetActorLocation(),
			bDiscovered ? EProtoCompassMarkerType::LocationDiscovered : EProtoCompassMarkerType::LocationUndiscovered,
			FLinearColor::White,
			false,
			Distance <= CloseMarkerDistance,
			ViewData))
		{
			ViewData.bHollow = !bDiscovered;
			MarkerViewData.Add(ViewData);
		}
	}
}

void UProtoCompassComponent::AddPlayerMapMarkers(const AProtoPlayer* Player, TArray<FProtoCompassMarkerViewData>& MarkerViewData) const
{
	if (!bShowPlayerMapMarkers || !IsValid(Player))
	{
		return;
	}

	const UProtoLocationComponent* LocationComponent = Player->GetLocationComponent();
	if (!IsValid(LocationComponent))
	{
		return;
	}

	for (const FProtoMapMarker& MapMarker : LocationComponent->GetMapMarkers())
	{
		if (!MapMarker.bEnabled || MapMarker.MarkerId.IsNone())
		{
			continue;
		}

		const float Distance = FVector::Dist(Player->GetActorLocation(), MapMarker.WorldLocation);
		if (PlayerMapMarkerRange > 0.f && Distance > PlayerMapMarkerRange)
		{
			continue;
		}

		FProtoCompassMarkerViewData ViewData;
		if (MakeMarkerViewData(
			Player,
			MapMarker.MarkerId,
			nullptr,
			MapMarker.WorldLocation,
			EProtoCompassMarkerType::Regular,
			FLinearColor::White,
			false,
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
	bool bUseMarkerColor,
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
	OutViewData.bUseMarkerColor = bUseMarkerColor;
	OutViewData.bBlink = bBlink;
	OutViewData.bHollow = false;
	return true;
}
