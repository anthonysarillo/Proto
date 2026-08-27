// Sarillo Creative Co.


#include "World/Locations/ProtoLocationTrigger.h"

#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Player/Components/ProtoLocationComponent.h"
#include "Components/BoxComponent.h"
#include "Data/Locations/ProtoLocationData.h"
#include "World/Compass/ProtoCompassMarkerComponent.h"

AProtoLocationTrigger::AProtoLocationTrigger()
{
	PrimaryActorTick.bCanEverTick = false;

	TriggerBox = CreateDefaultSubobject<UBoxComponent>("TriggerBox");
	SetRootComponent(TriggerBox);
	TriggerBox->SetBoxExtent(FVector(200.f, 200.f, 100.f));
	TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TriggerBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	TriggerBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	CompassMarkerComponent = CreateDefaultSubobject<UProtoCompassMarkerComponent>("CompassMarkerComponent");
	CompassMarkerComponent->SetRegisterOnBeginPlay(false);
}

void AProtoLocationTrigger::BeginPlay()
{
	Super::BeginPlay();

	if (IsValid(TriggerBox))
	{
		TriggerBox->OnComponentBeginOverlap.AddUniqueDynamic(this, &ThisClass::HandleTriggerBeginOverlap);
	}
}

void AProtoLocationTrigger::HandleTriggerBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (bTriggerOnce && bHasTriggered)
	{
		return;
	}

	DiscoverLocationForPlayer(Cast<AProtoPlayer>(OtherActor));
}

void AProtoLocationTrigger::DiscoverLocationForPlayer(AProtoPlayer* Player)
{
	if (!IsValid(Player) || !IsValid(LocationData))
	{
		return;
	}

	UProtoLocationComponent* LocationComponent = Player->GetLocationComponent();
	if (!IsValid(LocationComponent))
	{
		return;
	}

	const bool bDiscovered = LocationComponent->DiscoverLocation(LocationData);
	bHasTriggered = bHasTriggered || bDiscovered;
}
