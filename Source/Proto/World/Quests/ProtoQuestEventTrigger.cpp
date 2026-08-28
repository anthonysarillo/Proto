// Sarillo Creative Co.


#include "World/Quests/ProtoQuestEventTrigger.h"

#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Player/Components/ProtoQuestComponent.h"
#include "Components/BoxComponent.h"
#include "Subsystems/ProtoWorldRegistrySubsystem.h"
#include "World/Compass/ProtoCompassMarkerComponent.h"
#include "TimerManager.h"

AProtoQuestEventTrigger::AProtoQuestEventTrigger()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>("SceneRoot");
	SetRootComponent(SceneRoot);

	TriggerBox = CreateDefaultSubobject<UBoxComponent>("TriggerBox");
	TriggerBox->SetupAttachment(SceneRoot);
	TriggerBox->SetBoxExtent(FVector(100.f));
	TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TriggerBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	TriggerBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	CompassMarkerComponent = CreateDefaultSubobject<UProtoCompassMarkerComponent>("CompassMarkerComponent");
	CompassMarkerComponent->SetRegisterOnBeginPlay(false);
}

void AProtoQuestEventTrigger::BeginPlay()
{
	Super::BeginPlay();

	if (UProtoWorldRegistrySubsystem* RegistrySubsystem = GetWorld() ? GetWorld()->GetSubsystem<UProtoWorldRegistrySubsystem>() : nullptr)
	{
		RegistrySubsystem->RegisterQuestEventTrigger(this);
	}

	if (IsValid(TriggerBox))
	{
		TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::HandleTriggerBeginOverlap);
	}

	if (bAdvanceIfPlayerAlreadyOverlapping && IsValid(TriggerBox) && GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(
			AlreadyOverlappingTimerHandle,
			this,
			&ThisClass::HandleAlreadyOverlappingCheck,
			AlreadyOverlappingCheckRate,
			true);
	}
}

void AProtoQuestEventTrigger::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(AlreadyOverlappingTimerHandle);
		if (UProtoWorldRegistrySubsystem* RegistrySubsystem = World->GetSubsystem<UProtoWorldRegistrySubsystem>())
		{
			RegistrySubsystem->UnregisterQuestEventTrigger(this);
		}
	}

	Super::EndPlay(EndPlayReason);
}

void AProtoQuestEventTrigger::HandleTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bTriggerOnce && bHasTriggered)
	{
		return;
	}

	AProtoPlayer* Player = Cast<AProtoPlayer>(OtherActor);
	if (!IsValid(Player))
	{
		return;
	}

	TryRunQuestTrigger(Player);
}

void AProtoQuestEventTrigger::HandleAlreadyOverlappingCheck()
{
	if (bTriggerOnce && bHasTriggered)
	{
		if (GetWorld())
		{
			GetWorld()->GetTimerManager().ClearTimer(AlreadyOverlappingTimerHandle);
		}
		return;
	}

	if (!IsValid(TriggerBox))
	{
		return;
	}

	TArray<AActor*> OverlappingActors;
	TriggerBox->GetOverlappingActors(OverlappingActors, AProtoPlayer::StaticClass());
	for (AActor* OverlappingActor : OverlappingActors)
	{
		if (AProtoPlayer* Player = Cast<AProtoPlayer>(OverlappingActor))
		{
			if (TryRunQuestTrigger(Player) && bTriggerOnce)
			{
				if (GetWorld())
				{
					GetWorld()->GetTimerManager().ClearTimer(AlreadyOverlappingTimerHandle);
				}
				return;
			}
		}
	}
}

bool AProtoQuestEventTrigger::TryRunQuestTrigger(AProtoPlayer* Player)
{
	if (bTriggerOnce && bHasTriggered)
	{
		return false;
	}

	if (!IsValid(Player))
	{
		return false;
	}

	UProtoQuestComponent* QuestComponent = Player->GetQuestComponent();
	if (!IsValid(QuestComponent))
	{
		return false;
	}

	bool bDidQuestWork = false;
	if (IsValid(QuestToStart))
	{
		bDidQuestWork |= QuestComponent->StartQuest(QuestToStart);
	}

	if (QuestEventTag.IsValid())
	{
		bDidQuestWork |= IsValid(QuestToAdvance)
			? QuestComponent->AdvanceSpecificQuestByEvent(QuestToAdvance, QuestEventTag)
			: QuestComponent->AdvanceQuestByEvent(QuestEventTag);
	}

	if (bDidQuestWork)
	{
		bHasTriggered = true;
	}

	return bDidQuestWork;
}
