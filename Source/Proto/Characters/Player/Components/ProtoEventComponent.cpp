// Sarillo Creative Co.

#include "Characters/Player/Components/ProtoEventComponent.h"

#include "Characters/Player/Components/ProtoChallengeComponent.h"
#include "Characters/Player/Components/ProtoHonorComponent.h"
#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/Components/ProtoQuestComponent.h"
#include "Characters/Player/Components/ProtoRespectComponent.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Data/Attributes/ProtoPerkData.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/Locations/ProtoLocationData.h"
#include "Data/World/ProtoTribeData.h"
#include "FunctionLibraries/ProtoRewardFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Subsystems/ProtoTimeSubsystem.h"

UProtoEventComponent::UProtoEventComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoEventComponent::InitializeEventDependencies(
	UProtoHonorComponent* NewHonorComponent,
	UProtoRespectComponent* NewRespectComponent,
	UProtoProgressionComponent* NewProgressionComponent,
	UProtoPerkComponent* NewPerkComponent,
	UProtoChallengeComponent* NewChallengeComponent)
{
	HonorComponent = NewHonorComponent;
	RespectComponent = NewRespectComponent;
	ProgressionComponent = NewProgressionComponent;
	PerkComponent = NewPerkComponent;
	ChallengeComponent = NewChallengeComponent;
}

bool UProtoEventComponent::RecordEvent(UProtoEventData* EventData, AActor* InstigatorActor, AActor* TargetActor, UProtoLocationData* LocationData)
{
	if (!IsValid(EventData))
	{
		return false;
	}

	if (EventData->bRecordOnlyOnce
		&& (EventData->bRecordOncePerTarget
			? HasRecordedEventForTarget(EventData, TargetActor)
			: HasRecordedEvent(EventData)))
	{
		UE_LOG(LogTemp, Log, TEXT("Proto event skipped because it is one-time and already recorded: %s Target=%s."),
			*GetNameSafe(EventData),
			*GetActorEventName(TargetActor).ToString());
		return false;
	}

	ApplyEventConsequences(EventData);

	const FProtoRecordedEvent RecordedEvent = MakeRecordedEvent(EventData, InstigatorActor, TargetActor, LocationData);
	RecordedEvents.Add(RecordedEvent);
	TrimRecordedEvents();
	OnEventRecorded.Broadcast(RecordedEvent);
	AdvanceQuestsForEvent(EventData);

	UE_LOG(LogTemp, Log, TEXT("Proto event recorded: %s Tag=%s RespectDelta=%d Location=%s Instigator=%s Target=%s."),
		*RecordedEvent.EventId.ToString(),
		*RecordedEvent.EventTag.ToString(),
		RecordedEvent.RespectDelta,
		*GetNameSafe(RecordedEvent.LocationData.Get()),
		*RecordedEvent.InstigatorName.ToString(),
		*RecordedEvent.TargetName.ToString());

	return true;
}

bool UProtoEventComponent::HasRecordedEvent(const UProtoEventData* EventData) const
{
	if (!IsValid(EventData))
	{
		return false;
	}

	for (const FProtoRecordedEvent& RecordedEvent : RecordedEvents)
	{
		if (RecordedEvent.EventData == EventData)
		{
			return true;
		}
	}

	return false;
}

bool UProtoEventComponent::HasRecordedEventForTarget(const UProtoEventData* EventData, AActor* TargetActor) const
{
	if (!IsValid(EventData))
	{
		return false;
	}

	const FName TargetName = GetActorEventName(TargetActor);
	if (TargetName.IsNone())
	{
		return HasRecordedEvent(EventData);
	}

	for (const FProtoRecordedEvent& RecordedEvent : RecordedEvents)
	{
		if (RecordedEvent.EventData == EventData && RecordedEvent.TargetName == TargetName)
		{
			return true;
		}
	}

	return false;
}

FProtoSavedEventState UProtoEventComponent::MakeSaveData() const
{
	FProtoSavedEventState SaveData;

	for (const FProtoRecordedEvent& RecordedEvent : RecordedEvents)
	{
		FProtoSavedRecordedEvent SavedEvent;
		SavedEvent.EventData = RecordedEvent.EventData;
		SavedEvent.EventId = RecordedEvent.EventId;
		SavedEvent.EventTag = RecordedEvent.EventTag;
		SavedEvent.EventName = RecordedEvent.EventName;
		SavedEvent.RealTime = RecordedEvent.RealTime;
		SavedEvent.WorldTimeSeconds = RecordedEvent.WorldTimeSeconds;
		SavedEvent.GameDay = RecordedEvent.GameDay;
		SavedEvent.GameHour = RecordedEvent.GameHour;
		SavedEvent.MapName = RecordedEvent.MapName;
		SavedEvent.LocationData = RecordedEvent.LocationData;
		SavedEvent.EventLocation = RecordedEvent.EventLocation;
		SavedEvent.InstigatorName = RecordedEvent.InstigatorName;
		SavedEvent.TargetName = RecordedEvent.TargetName;
		SavedEvent.RespectDelta = RecordedEvent.RespectDelta;
		SavedEvent.ExperienceGained = RecordedEvent.ExperienceGained;
		SaveData.RecordedEvents.Add(SavedEvent);
	}

	return SaveData;
}

void UProtoEventComponent::ApplySaveData(const FProtoSavedEventState& SaveData)
{
	RecordedEvents.Reset();

	for (const FProtoSavedRecordedEvent& SavedEvent : SaveData.RecordedEvents)
	{
		FProtoRecordedEvent RecordedEvent;
		RecordedEvent.EventData = SavedEvent.EventData.LoadSynchronous();
		RecordedEvent.EventId = SavedEvent.EventId;
		RecordedEvent.EventTag = SavedEvent.EventTag;
		RecordedEvent.EventName = SavedEvent.EventName;
		RecordedEvent.RealTime = SavedEvent.RealTime;
		RecordedEvent.WorldTimeSeconds = SavedEvent.WorldTimeSeconds;
		RecordedEvent.GameDay = SavedEvent.GameDay;
		RecordedEvent.GameHour = SavedEvent.GameHour;
		RecordedEvent.MapName = SavedEvent.MapName;
		RecordedEvent.LocationData = SavedEvent.LocationData.LoadSynchronous();
		RecordedEvent.EventLocation = SavedEvent.EventLocation;
		RecordedEvent.InstigatorName = SavedEvent.InstigatorName;
		RecordedEvent.TargetName = SavedEvent.TargetName;
		RecordedEvent.RespectDelta = SavedEvent.RespectDelta;
		RecordedEvent.ExperienceGained = SavedEvent.ExperienceGained;
		RecordedEvents.Add(RecordedEvent);
	}

	TrimRecordedEvents();
}

void UProtoEventComponent::ApplyEventConsequences(const UProtoEventData* EventData) const
{
	if (!IsValid(EventData))
	{
		return;
	}

	bool bChallengeReportsProgressed = EventData->ChallengeReports.IsEmpty();
	if (IsValid(ChallengeComponent))
	{
		for (const FProtoEventChallengeReport& ChallengeReport : EventData->ChallengeReports)
		{
			if (!ChallengeReport.Requirement.IsNone())
			{
				bChallengeReportsProgressed |= ChallengeComponent->ReportOther(ChallengeReport.Requirement, FMath::Max(1, ChallengeReport.Amount));
			}
		}
	}

	if (!bChallengeReportsProgressed)
	{
		return;
	}

	if (IsValid(RespectComponent) && EventData->RespectDelta != 0)
	{
		RespectComponent->AddRespect(EventData->RespectDelta);
		QueueGameplayPopupMessage(FText::Format(
			EventData->RespectDelta > 0
				? NSLOCTEXT("ProtoEventComponent", "RespectGainedFormat", "Respect gained: +{0}")
				: NSLOCTEXT("ProtoEventComponent", "RespectLostFormat", "Respect lost: {0}"),
			FText::AsNumber(EventData->RespectDelta)));
	}

	if (IsValid(HonorComponent))
	{
		for (const FProtoEventHonorDelta& HonorDelta : EventData->HonorDeltas)
		{
			if (IsValid(HonorDelta.TribeData) && HonorDelta.HonorDelta != 0)
			{
				HonorComponent->AddHonorForTribe(HonorDelta.TribeData, HonorDelta.HonorDelta);
				QueueGameplayPopupMessage(FText::Format(
					HonorDelta.HonorDelta > 0
						? NSLOCTEXT("ProtoEventComponent", "HonorGainedFormat", "Honor gained with {0}: +{1}")
						: NSLOCTEXT("ProtoEventComponent", "HonorLostFormat", "Honor lost with {0}: {1}"),
					HonorDelta.TribeData->DisplayName,
					FText::AsNumber(HonorDelta.HonorDelta)));
			}
		}
	}

	if (EventData->Reward.HasAnyReward())
	{
		const UWorld* World = GetWorld();
		AProtoPlayerController* PlayerController = IsValid(World)
			? Cast<AProtoPlayerController>(World->GetFirstPlayerController())
			: nullptr;
		AProtoPlayer* ProtoPlayer = IsValid(PlayerController)
			? Cast<AProtoPlayer>(PlayerController->GetPawn())
			: nullptr;
		UProtoRewardFunctionLibrary::ApplyRewardBundle(ProtoPlayer, EventData->Reward, ProtoPlayer, ProtoPlayer);
	}
}

void UProtoEventComponent::AdvanceQuestsForEvent(const UProtoEventData* EventData) const
{
	if (!IsValid(EventData) || !EventData->EventTag.IsValid())
	{
		return;
	}

	const UWorld* World = GetWorld();
	AProtoPlayerController* PlayerController = IsValid(World)
		? Cast<AProtoPlayerController>(World->GetFirstPlayerController())
		: nullptr;
	AProtoPlayer* ProtoPlayer = IsValid(PlayerController)
		? Cast<AProtoPlayer>(PlayerController->GetPawn())
		: nullptr;
	UProtoQuestComponent* QuestComponent = IsValid(ProtoPlayer)
		? ProtoPlayer->GetQuestComponent()
		: nullptr;
	if (IsValid(QuestComponent))
	{
		QuestComponent->AdvanceQuestByEvent(EventData->EventTag);
	}
}

FProtoRecordedEvent UProtoEventComponent::MakeRecordedEvent(UProtoEventData* EventData, AActor* InstigatorActor, AActor* TargetActor, UProtoLocationData* LocationData) const
{
	const AActor* LocationSource = IsValid(TargetActor) ? TargetActor : InstigatorActor;
	const UWorld* World = IsValid(LocationSource) ? LocationSource->GetWorld() : GetWorld();

	FProtoRecordedEvent RecordedEvent;
	RecordedEvent.EventData = EventData;
	RecordedEvent.EventId = EventData->EventId;
	RecordedEvent.EventTag = EventData->EventTag;
	RecordedEvent.EventName = EventData->DisplayName;
	RecordedEvent.RealTime = FDateTime::Now();
	if (IsValid(World))
	{
		if (const UProtoTimeSubsystem* TimeSubsystem = World->GetSubsystem<UProtoTimeSubsystem>())
		{
			RecordedEvent.WorldTimeSeconds = TimeSubsystem->GetTotalGameSeconds();
			RecordedEvent.GameDay = TimeSubsystem->GetGameDay();
			RecordedEvent.GameHour = TimeSubsystem->GetGameHour();
		}
		else
		{
			RecordedEvent.WorldTimeSeconds = UGameplayStatics::GetTimeSeconds(World);
		}
	}
	RecordedEvent.MapName = GetWorldMapName(World);
	RecordedEvent.LocationData = LocationData;
	RecordedEvent.EventLocation = IsValid(LocationSource) ? LocationSource->GetActorLocation() : FVector::ZeroVector;
	RecordedEvent.InstigatorName = GetActorEventName(InstigatorActor);
	RecordedEvent.TargetName = GetActorEventName(TargetActor);
	RecordedEvent.RespectDelta = EventData->RespectDelta;
	RecordedEvent.ExperienceGained = EventData->Reward.ExperienceGained;
	return RecordedEvent;
}

void UProtoEventComponent::TrimRecordedEvents()
{
	if (MaxRecordedEvents <= 0)
	{
		return;
	}

	while (RecordedEvents.Num() > MaxRecordedEvents)
	{
		RecordedEvents.RemoveAt(0);
	}
}

void UProtoEventComponent::QueueGameplayPopupMessage(const FText& Message) const
{
	if (Message.IsEmpty())
	{
		return;
	}

	const UWorld* World = GetWorld();
	AProtoPlayerController* PlayerController = IsValid(World)
		? Cast<AProtoPlayerController>(World->GetFirstPlayerController())
		: nullptr;
	if (IsValid(PlayerController))
	{
		PlayerController->QueueGameplayPopupMessage(Message);
	}
}

void UProtoEventComponent::ShowExperiencePopup(int32 ExperienceGained, int32 PreviousPlayerLevel, int32 PreviousExperience, int32 PreviousExperienceRequiredForCurrentLevel, int32 PreviousExperienceRequiredForNextLevel) const
{
	if (!IsValid(ProgressionComponent))
	{
		return;
	}

	const UWorld* World = GetWorld();
	AProtoPlayerController* PlayerController = IsValid(World)
		? Cast<AProtoPlayerController>(World->GetFirstPlayerController())
		: nullptr;
	if (IsValid(PlayerController))
	{
		PlayerController->ShowExperiencePopup(
			ExperienceGained,
			PreviousPlayerLevel,
			PreviousExperience,
			PreviousExperienceRequiredForCurrentLevel,
			PreviousExperienceRequiredForNextLevel,
			ProgressionComponent->GetPlayerLevel(),
			ProgressionComponent->GetCurrentExperience(),
			ProgressionComponent->GetExperienceRequiredForCurrentLevel(),
			ProgressionComponent->GetExperienceToNextLevel());
	}
}

FName UProtoEventComponent::GetActorEventName(const AActor* Actor)
{
	return IsValid(Actor) ? Actor->GetFName() : NAME_None;
}

FName UProtoEventComponent::GetWorldMapName(const UWorld* World)
{
	if (!IsValid(World))
	{
		return NAME_None;
	}

	FString MapName = World->GetMapName();
	MapName.RemoveFromStart(World->StreamingLevelsPrefix);
	return FName(*MapName);
}
