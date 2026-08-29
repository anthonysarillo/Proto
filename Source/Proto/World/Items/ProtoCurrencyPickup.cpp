// Sarillo Creative Co.

#include "World/Items/ProtoCurrencyPickup.h"

#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/Components/ProtoEventComponent.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactTypes.h"
#include "Data/Crime/ProtoCrimeData.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/World/ProtoTribeData.h"
#include "FunctionLibraries/ProtoCrimeFunctionLibrary.h"

namespace
{
FGameplayTag ResolveCurrencyCrimeOwnerTribe(FGameplayTag OwnerTribe, const UProtoTribeData* OwnerTribeData, const UProtoCrimeData* CrimeData)
{
	if (OwnerTribe.IsValid())
	{
		return OwnerTribe;
	}

	if (IsValid(OwnerTribeData) && OwnerTribeData->TribeTag.IsValid())
	{
		return OwnerTribeData->TribeTag;
	}

	if (IsValid(CrimeData))
	{
		if (CrimeData->OwnerTribe.IsValid())
		{
			return CrimeData->OwnerTribe;
		}

		if (IsValid(CrimeData->OwnerTribeData.Get()))
		{
			return CrimeData->OwnerTribeData->TribeTag;
		}
	}

	return FGameplayTag();
}

UProtoEventData* ResolveCurrencyWitnessedTheftEvent(const UProtoEventData* OverrideEvent, const UProtoEventData* LegacyEvent, const UProtoCrimeData* CrimeData)
{
	if (IsValid(OverrideEvent))
	{
		return const_cast<UProtoEventData*>(OverrideEvent);
	}

	if (IsValid(CrimeData) && IsValid(CrimeData->WitnessedTheftEvent))
	{
		return CrimeData->WitnessedTheftEvent.Get();
	}

	return const_cast<UProtoEventData*>(LegacyEvent);
}

UProtoEventData* ResolveCurrencyUnwitnessedTheftEvent(const UProtoEventData* OverrideEvent, const UProtoCrimeData* CrimeData)
{
	if (IsValid(OverrideEvent))
	{
		return const_cast<UProtoEventData*>(OverrideEvent);
	}

	return IsValid(CrimeData) ? CrimeData->UnwitnessedTheftEvent.Get() : nullptr;
}
}

AProtoCurrencyPickup::AProtoCurrencyPickup()
{
	PrimaryActorTick.bCanEverTick = false;

	CurrencyMesh = CreateDefaultSubobject<UStaticMeshComponent>("CurrencyMesh");
	SetRootComponent(CurrencyMesh);
	CurrencyMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CurrencyMesh->SetCollisionObjectType(ECC_PhysicsBody);
	CurrencyMesh->SetCollisionResponseToAllChannels(ECR_Block);
	CurrencyMesh->SetSimulatePhysics(false);

	ContactCollision = CreateDefaultSubobject<USphereComponent>("ContactCollision");
	ContactCollision->SetupAttachment(CurrencyMesh);
	ContactCollision->InitSphereRadius(72.f);
	ContactCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ContactCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	ContactCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactableComponent = CreateDefaultSubobject<UProtoContactableComponent>("ContactableComponent");
}

void AProtoCurrencyPickup::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	ApplyCurrencyContactInfo();
}

void AProtoCurrencyPickup::BeginPlay()
{
	Super::BeginPlay();
	ApplyCurrencyContactInfo();
	ApplyCurrencyPhysics();

	if (IsValid(ContactableComponent))
	{
		ContactableComponent->OnContacted.AddUniqueDynamic(this, &ThisClass::HandleContacted);
	}
}

void AProtoCurrencyPickup::ApplyCurrencyContactInfo()
{
	if (!IsValid(ContactableComponent))
	{
		return;
	}

	ContactableComponent->SetRuntimeContactInfo(
		EProtoContactableType::Pickup,
		DisplayName,
		bOwned && !IllegalPickupActionText.IsEmpty() ? IllegalPickupActionText : PickupActionText,
		bOwned
			? IllegalPromptDetailText
			: FText::Format(NSLOCTEXT("ProtoCurrencyPickup", "CurrencyPromptDetailFormat", "${0}"), FText::AsNumber(CurrencyAmount)),
		CurrencyAmount > 0);
}

void AProtoCurrencyPickup::ApplyCurrencyPhysics()
{
	if (!IsValid(CurrencyMesh) || !IsValid(CurrencyMesh->GetStaticMesh()))
	{
		return;
	}

	CurrencyMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CurrencyMesh->SetCollisionObjectType(ECC_PhysicsBody);
	CurrencyMesh->SetCollisionResponseToAllChannels(ECR_Block);

	if (bIgnorePawnCollisionWhileSimulating)
	{
		CurrencyMesh->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	}

	CurrencyMesh->SetSimulatePhysics(bSimulatePhysics);
	CurrencyMesh->WakeAllRigidBodies();
}

void AProtoCurrencyPickup::HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor)
{
	if (!IsValid(ContactingActor) || CurrencyAmount <= 0)
	{
		return;
	}

	UProtoInventoryComponent* InventoryComponent = ContactingActor->FindComponentByClass<UProtoInventoryComponent>();
	if (!IsValid(InventoryComponent))
	{
		UE_LOG(LogTemp, Warning, TEXT("Currency pickup failed: %s has no inventory component."), *GetNameSafe(ContactingActor));
		return;
	}

	if (!InventoryComponent->AddCurrency(CurrencyAmount))
	{
		UE_LOG(LogTemp, Warning, TEXT("Currency pickup failed: inventory rejected %d currency."), CurrencyAmount);
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("Currency pickup succeeded: %s picked up %d currency."), *GetNameSafe(ContactingActor), CurrencyAmount);

	if (bOwned)
	{
		const UProtoCrimeData* SourceCrimeData = CrimeData;
		UProtoCrimeFunctionLibrary::ReportCrime(
			this,
			ContactingActor,
			this,
			ResolveCurrencyCrimeOwnerTribe(OwnerTribe, OwnerTribeData, SourceCrimeData),
			ResolveCurrencyWitnessedTheftEvent(WitnessedCrimeEvent.Get(), EventToRecordOnIllegalPickup.Get(), SourceCrimeData),
			ResolveCurrencyUnwitnessedTheftEvent(UnwitnessedCrimeEvent.Get(), SourceCrimeData),
			IsValid(SourceCrimeData) ? SourceCrimeData->WitnessRadius : CrimeWitnessRadius,
			IsValid(SourceCrimeData) ? SourceCrimeData->bRequiresLineOfSight : bCrimeRequiresLineOfSight,
			IsValid(SourceCrimeData) ? SourceCrimeData->bAlertWitnesses : bAlertWitnessesOnCrime,
			IsValid(SourceCrimeData) ? SourceCrimeData->TheftWitnessReaction : EProtoCrimeWitnessReaction::Attack);
	}

	if (IsValid(EventToRecordOnPickup))
	{
		if (AProtoPlayer* Player = Cast<AProtoPlayer>(ContactingActor))
		{
			AProtoPlayerState* ProtoPlayerState = Player->GetPlayerState<AProtoPlayerState>();
			UProtoEventComponent* EventComponent = IsValid(ProtoPlayerState)
				? ProtoPlayerState->GetEventComponent()
				: nullptr;
			if (IsValid(EventComponent))
			{
				EventComponent->RecordEvent(EventToRecordOnPickup, Player, this);
			}
		}
	}

	if (bDestroyOnContact)
	{
		Destroy();
	}
}
