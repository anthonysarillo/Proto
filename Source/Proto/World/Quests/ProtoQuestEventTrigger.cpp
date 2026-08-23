// Sarillo Creative Co.


#include "World/Quests/ProtoQuestEventTrigger.h"

#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Player/Components/ProtoQuestComponent.h"
#include "Components/BoxComponent.h"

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
}

void AProtoQuestEventTrigger::BeginPlay()
{
	Super::BeginPlay();

	if (IsValid(TriggerBox))
	{
		TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::HandleTriggerBeginOverlap);
	}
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

	UProtoQuestComponent* QuestComponent = Player->GetQuestComponent();
	if (!IsValid(QuestComponent))
	{
		return;
	}

	if (bTriggerOnce)
	{
		bHasTriggered = true;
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

	if (!bTriggerOnce)
	{
		bHasTriggered = bDidQuestWork;
	}
}
