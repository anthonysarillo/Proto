// Sarillo Creative Co.

#include "World/Zones/ProtoZoneVolume.h"

#include "Characters/Player/Components/ProtoEventComponent.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Components/BoxComponent.h"
#include "Data/Access/ProtoAccessData.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/World/ProtoTribeData.h"
#include "World/Access/ProtoAccessComponent.h"

AProtoZoneVolume::AProtoZoneVolume()
{
	PrimaryActorTick.bCanEverTick = false;

	ZoneBox = CreateDefaultSubobject<UBoxComponent>(TEXT("ZoneBox"));
	SetRootComponent(ZoneBox);
	ZoneBox->SetBoxExtent(FVector(400.f, 400.f, 200.f));
	ZoneBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ZoneBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	ZoneBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

void AProtoZoneVolume::BeginPlay()
{
	Super::BeginPlay();

	if (IsValid(ZoneBox))
	{
		ZoneBox->OnComponentBeginOverlap.AddUniqueDynamic(this, &ThisClass::HandleZoneBeginOverlap);
		ZoneBox->OnComponentEndOverlap.AddUniqueDynamic(this, &ThisClass::HandleZoneEndOverlap);
	}
}

void AProtoZoneVolume::HandleZoneBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComponent,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	(void)OverlappedComponent;
	(void)OtherComponent;
	(void)OtherBodyIndex;
	(void)bFromSweep;
	(void)SweepResult;

	AProtoPlayer* Player = Cast<AProtoPlayer>(OtherActor);
	if (!bZoneEnabled || !IsValid(Player) || IsPlayerAllowedInZone(Player))
	{
		return;
	}

	ApplyZoneStatus(Player);
	RecordEnterEvent(Player);
}

void AProtoZoneVolume::HandleZoneEndOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComponent,
	int32 OtherBodyIndex)
{
	(void)OverlappedComponent;
	(void)OtherComponent;
	(void)OtherBodyIndex;

	AProtoPlayer* Player = Cast<AProtoPlayer>(OtherActor);
	if (IsValid(Player))
	{
		ClearZoneStatus(Player);
	}
}

bool AProtoZoneVolume::IsPlayerAllowedInZone(AProtoPlayer* Player) const
{
	if (!IsValid(AccessData))
	{
		return false;
	}

	UProtoAccessComponent* TemporaryAccessComponent = NewObject<UProtoAccessComponent>(const_cast<AProtoZoneVolume*>(this));
	if (!IsValid(TemporaryAccessComponent))
	{
		return false;
	}

	TemporaryAccessComponent->SetAccessData(AccessData, true);
	return TemporaryAccessComponent->TryAccess(Player).bAllowed;
}

void AProtoZoneVolume::ApplyZoneStatus(AProtoPlayer* Player)
{
	if (!bShowWorldStatusWhileInside || !IsValid(Player))
	{
		return;
	}

	if (AProtoPlayerController* PlayerController = Cast<AProtoPlayerController>(Player->GetController()))
	{
		FProtoWorldStatusTextStyle ResolvedTextStyle = WorldStatusTextStyle;
		ResolvedTextStyle.bOverrideTextColor = true;
		PlayerController->SetWorldStatusWithStyle(this, WorldStatusText, WorldStatusType, WorldStatusColor, WorldStatusPriority, ResolvedTextStyle);
	}
}

void AProtoZoneVolume::ClearZoneStatus(AProtoPlayer* Player)
{
	if (!IsValid(Player))
	{
		return;
	}

	if (AProtoPlayerController* PlayerController = Cast<AProtoPlayerController>(Player->GetController()))
	{
		PlayerController->ClearWorldStatus(this);
	}
}

void AProtoZoneVolume::RecordEnterEvent(AProtoPlayer* Player)
{
	if (!IsValid(EventToRecordOnEnter) || !IsValid(Player))
	{
		return;
	}

	AProtoPlayerState* PlayerState = Player->GetPlayerState<AProtoPlayerState>();
	UProtoEventComponent* EventComponent = IsValid(PlayerState) ? PlayerState->GetEventComponent() : nullptr;
	if (IsValid(EventComponent))
	{
		EventComponent->RecordEvent(EventToRecordOnEnter, Player, this);
	}
}
