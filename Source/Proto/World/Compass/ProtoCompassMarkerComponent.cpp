// Sarillo Creative Co.


#include "ProtoCompassMarkerComponent.h"

#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Player/Components/ProtoCompassComponent.h"
#include "Kismet/GameplayStatics.h"

UProtoCompassMarkerComponent::UProtoCompassMarkerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoCompassMarkerComponent::BeginPlay()
{
	Super::BeginPlay();

	if (bRegisterOnBeginPlay)
	{
		RegisterCompassMarker();
	}
}

void UProtoCompassMarkerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (bRemoveOnEndPlay)
	{
		UnregisterCompassMarker();
	}

	Super::EndPlay(EndPlayReason);
}

void UProtoCompassMarkerComponent::RegisterCompassMarker()
{
	if (!bEnabled)
	{
		return;
	}

	UProtoCompassComponent* CompassComponent = GetPlayerCompassComponent();
	AActor* OwnerActor = GetOwner();
	if (!IsValid(CompassComponent) || !IsValid(OwnerActor))
	{
		return;
	}

	CompassComponent->AddOrUpdateCompassActorMarker(GetResolvedMarkerId(), OwnerActor, MarkerColor);
}

void UProtoCompassMarkerComponent::UnregisterCompassMarker()
{
	UProtoCompassComponent* CompassComponent = GetPlayerCompassComponent();
	AActor* OwnerActor = GetOwner();
	if (!IsValid(CompassComponent) || !IsValid(OwnerActor))
	{
		return;
	}

	CompassComponent->RemoveCompassMarkerForActor(OwnerActor);
}

void UProtoCompassMarkerComponent::SetCompassMarkerEnabled(bool bNewEnabled)
{
	if (bEnabled == bNewEnabled)
	{
		return;
	}

	bEnabled = bNewEnabled;
	if (bEnabled)
	{
		RegisterCompassMarker();
	}
	else
	{
		UnregisterCompassMarker();
	}
}

FName UProtoCompassMarkerComponent::GetResolvedMarkerId() const
{
	if (!MarkerId.IsNone())
	{
		return MarkerId;
	}

	const AActor* OwnerActor = GetOwner();
	return IsValid(OwnerActor) ? OwnerActor->GetFName() : NAME_None;
}

void UProtoCompassMarkerComponent::SetRegisterOnBeginPlay(bool bNewRegisterOnBeginPlay)
{
	bRegisterOnBeginPlay = bNewRegisterOnBeginPlay;
}

UProtoCompassComponent* UProtoCompassMarkerComponent::GetPlayerCompassComponent() const
{
	const AProtoPlayer* Player = GetLocalProtoPlayer();
	return IsValid(Player) ? Player->GetCompassComponent() : nullptr;
}

AProtoPlayer* UProtoCompassMarkerComponent::GetLocalProtoPlayer() const
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	return Cast<AProtoPlayer>(PlayerPawn);
}
