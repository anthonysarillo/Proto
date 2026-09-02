// Sarillo Creative Co.

#include "World/Items/ProtoWorldItem.h"

#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/Components/ProtoEventComponent.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactTypes.h"
#include "Data/Crime/ProtoCrimeData.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/World/ProtoTribeData.h"
#include "Engine/StaticMesh.h"
#include "FunctionLibraries/ProtoCrimeFunctionLibrary.h"
#include "FunctionLibraries/ProtoItemValueFunctionLibrary.h"
#include "PhysicsEngine/BodySetup.h"
#include "Subsystems/ProtoSaveSubsystem.h"
#include "Subsystems/ProtoWorldRegistrySubsystem.h"
#include "World/Compass/ProtoCompassMarkerComponent.h"

namespace
{
FGameplayTag ResolveWorldItemCrimeOwnerTribe(FGameplayTag OwnerTribe, const UProtoTribeData* OwnerTribeData, const UProtoCrimeData* CrimeData)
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

UProtoEventData* ResolveWorldItemWitnessedTheftEvent(const UProtoEventData* OverrideEvent, const UProtoEventData* LegacyEvent, const UProtoCrimeData* CrimeData)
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

UProtoEventData* ResolveWorldItemUnwitnessedTheftEvent(const UProtoEventData* OverrideEvent, const UProtoCrimeData* CrimeData)
{
	if (IsValid(OverrideEvent))
	{
		return const_cast<UProtoEventData*>(OverrideEvent);
	}

	return IsValid(CrimeData) ? CrimeData->UnwitnessedTheftEvent.Get() : nullptr;
}

FText MakeWorldItemContactDetailText(const UProtoItemData* ItemData, int32 Quantity, float Condition)
{
	return UProtoItemValueFunctionLibrary::MakeItemDetailText(ItemData, Quantity, Condition);
}

FName MakeRuntimeWorldItemStateId()
{
	const FGuid RuntimeGuid = FGuid::NewGuid();
	return FName(*FString::Printf(TEXT("RuntimeWorldItem_%s"), *RuntimeGuid.ToString(EGuidFormats::Digits)));
}
}

AProtoWorldItem::AProtoWorldItem()
{
	PrimaryActorTick.bCanEverTick = false;

	ItemMesh = CreateDefaultSubobject<UStaticMeshComponent>("ItemMesh");
	SetRootComponent(ItemMesh);
	ItemMesh->SetMobility(EComponentMobility::Movable);
	ItemMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	ItemMesh->SetCollisionObjectType(ECC_PhysicsBody);
	ItemMesh->SetCollisionResponseToAllChannels(ECR_Block);
	ItemMesh->SetEnableGravity(true);
	ItemMesh->SetSimulatePhysics(false);

	ContactCollision = CreateDefaultSubobject<USphereComponent>("ContactCollision");
	ContactCollision->SetupAttachment(ItemMesh);
	ContactCollision->InitSphereRadius(72.f);
	ContactCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ContactCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	ContactCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactableComponent = CreateDefaultSubobject<UProtoContactableComponent>("ContactableComponent");

	CompassMarkerComponent = CreateDefaultSubobject<UProtoCompassMarkerComponent>("CompassMarkerComponent");
	CompassMarkerComponent->SetRegisterOnBeginPlay(false);
}

void AProtoWorldItem::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	ApplyItemData();
}

void AProtoWorldItem::BeginPlay()
{
	Super::BeginPlay();

	if (UProtoWorldRegistrySubsystem* RegistrySubsystem = GetWorld() ? GetWorld()->GetSubsystem<UProtoWorldRegistrySubsystem>() : nullptr)
	{
		RegistrySubsystem->RegisterWorldItem(this);
	}

	ApplyItemData();
	ApplyWorldItemPhysics(FVector::ZeroVector);

	if (IsValid(ContactableComponent))
	{
		ContactableComponent->OnContacted.AddUniqueDynamic(this, &ThisClass::HandleContacted);
	}
}

void AProtoWorldItem::ApplyItemData()
{
	if (!IsValid(ItemData))
	{
		if (IsValid(ItemMesh))
		{
			ItemMesh->SetStaticMesh(nullptr);
		}

		if (IsValid(ContactableComponent))
		{
			ContactableComponent->SetRuntimeContactInfo(
				EProtoContactableType::Pickup,
				NSLOCTEXT("ProtoWorldItem", "MissingItemDisplayName", "Missing Item"),
				PickupActionText,
				FText::GetEmpty(),
				false);
		}
		return;
	}

	if (IsValid(ItemMesh))
	{
		ItemMesh->SetStaticMesh(ItemData->WorldMesh);
		ItemMesh->SetMobility(EComponentMobility::Movable);
	}

	if (IsValid(ContactableComponent))
	{
		const FText ResolvedActionText = bOwned && !IllegalPickupActionText.IsEmpty()
			? IllegalPickupActionText
			: PickupActionText;
		const FText ResolvedDetailText = bOwned
			? IllegalPromptDetailText
			: MakeWorldItemContactDetailText(ItemData, Quantity, Condition);
		ContactableComponent->SetRuntimeContactInfo(
			EProtoContactableType::Pickup,
			ItemData->DisplayName,
			ResolvedActionText,
			ResolvedDetailText,
			!bContactTemporarilySuppressed);
	}
}

void AProtoWorldItem::ConfigureWorldItem(UProtoItemData* NewItemData, int32 NewQuantity, bool bNewDestroyOnContact, int32 NewLoadedAmmo, float NewCondition)
{
	ItemData = NewItemData;
	Quantity = FMath::Max(1, NewQuantity);
	bDestroyOnContact = bNewDestroyOnContact;
	ClipAmmo = NewLoadedAmmo;
	Condition = NewCondition;
	bRuntimeSpawnedWorldItem = true;
	if (WorldStateId.IsNone())
	{
		WorldStateId = MakeRuntimeWorldItemStateId();
	}
	ApplyItemData();
}

FName AProtoWorldItem::GetWorldStateId() const
{
	return WorldStateId.IsNone() ? GetFName() : WorldStateId;
}

FProtoSavedWorldItemActorState AProtoWorldItem::MakeWorldItemSaveData() const
{
	FProtoSavedWorldItemActorState SaveData;
	SaveData.WorldStateId = GetWorldStateId();
	SaveData.WorldItemClass = GetClass();
	SaveData.ItemData = ItemData;
	SaveData.Transform = GetActorTransform();
	SaveData.Quantity = Quantity;
	SaveData.LoadedAmmo = ClipAmmo;
	SaveData.Condition = Condition;
	SaveData.bRuntimeSpawned = bRuntimeSpawnedWorldItem;
	return SaveData;
}

void AProtoWorldItem::ApplyWorldItemSaveData(const FProtoSavedWorldItemActorState& SaveData)
{
	SetActorTransform(SaveData.Transform, false, nullptr, ETeleportType::TeleportPhysics);
	WorldStateId = SaveData.WorldStateId;
	ItemData = SaveData.ItemData.LoadSynchronous();
	Quantity = FMath::Max(1, SaveData.Quantity);
	ClipAmmo = SaveData.LoadedAmmo;
	Condition = SaveData.Condition;
	bRuntimeSpawnedWorldItem = SaveData.bRuntimeSpawned;
	ApplyItemData();
	ApplyWorldItemPhysics(FVector::ZeroVector);
}

void AProtoWorldItem::EnableDroppedPhysics(const FVector& DropImpulse)
{
	ApplyWorldItemPhysicsInternal(DropImpulse, FVector::ZeroVector);
}

void AProtoWorldItem::LaunchPhysics(const FVector& LaunchVelocity)
{
	SuppressContactForSeconds(ThrownContactSuppressionSeconds);
	ApplyWorldItemPhysicsInternal(FVector::ZeroVector, LaunchVelocity);
}

void AProtoWorldItem::SuppressContactForSeconds(float SuppressionSeconds)
{
	if (SuppressionSeconds <= 0.f)
	{
		return;
	}

	SetContactTemporarilySuppressed(true);
	GetWorldTimerManager().ClearTimer(ContactSuppressionTimerHandle);
	GetWorldTimerManager().SetTimer(
		ContactSuppressionTimerHandle,
		this,
		&ThisClass::ClearContactSuppression,
		SuppressionSeconds,
		false);
}

void AProtoWorldItem::ApplyWorldItemPhysics(const FVector& OptionalImpulse)
{
	ApplyWorldItemPhysicsInternal(OptionalImpulse, FVector::ZeroVector);
}

void AProtoWorldItem::ApplyWorldItemPhysicsInternal(const FVector& OptionalImpulse, const FVector& OptionalLaunchVelocity)
{
	if (!IsValid(ItemMesh) || !IsValid(ItemMesh->GetStaticMesh()))
	{
		UE_LOG(LogTemp, Warning, TEXT("World item physics skipped for %s: missing item mesh."), *GetNameSafe(this));
		return;
	}

	ItemMesh->SetMobility(EComponentMobility::Movable);
	ItemMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	ItemMesh->SetCollisionObjectType(ECC_PhysicsBody);
	ItemMesh->SetCollisionResponseToAllChannels(ECR_Block);
	ItemMesh->SetEnableGravity(true);

	if (bIgnorePawnCollisionWhileSimulating)
	{
		ItemMesh->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	}

	ItemMesh->SetSimulatePhysics(bSimulatePhysics);
	ItemMesh->WakeAllRigidBodies();

	if (bLogPhysicsState)
	{
		const UStaticMesh* StaticMesh = ItemMesh->GetStaticMesh();
		const UBodySetup* BodySetup = StaticMesh ? StaticMesh->GetBodySetup() : nullptr;
		const int32 SimpleCollisionCount = BodySetup ? BodySetup->AggGeom.GetElementCount() : 0;

		UE_LOG(LogTemp, Log, TEXT("World item physics state: Actor=%s Mesh=%s WantsPhysics=%s IsSimulating=%s Gravity=%s Mobility=%d SimpleCollision=%d CollisionEnabled=%d ObjectType=%d."),
			*GetNameSafe(this),
			*GetNameSafe(StaticMesh),
			bSimulatePhysics ? TEXT("true") : TEXT("false"),
			ItemMesh->IsSimulatingPhysics() ? TEXT("true") : TEXT("false"),
			ItemMesh->IsGravityEnabled() ? TEXT("true") : TEXT("false"),
			static_cast<int32>(ItemMesh->GetMobility()),
			SimpleCollisionCount,
			static_cast<int32>(ItemMesh->GetCollisionEnabled()),
			static_cast<int32>(ItemMesh->GetCollisionObjectType()));
	}

	if (bSimulatePhysics && !OptionalImpulse.IsNearlyZero())
	{
		ItemMesh->AddImpulse(OptionalImpulse, NAME_None, true);
	}

	if (bSimulatePhysics && !OptionalLaunchVelocity.IsNearlyZero())
	{
		ItemMesh->SetPhysicsLinearVelocity(OptionalLaunchVelocity, false);
	}
}

void AProtoWorldItem::SetContactTemporarilySuppressed(bool bNewContactTemporarilySuppressed)
{
	bContactTemporarilySuppressed = bNewContactTemporarilySuppressed;

	if (IsValid(ContactCollision))
	{
		ContactCollision->SetCollisionEnabled(bContactTemporarilySuppressed
			? ECollisionEnabled::NoCollision
			: ECollisionEnabled::QueryOnly);
	}

	ApplyItemData();
}

void AProtoWorldItem::ClearContactSuppression()
{
	SetContactTemporarilySuppressed(false);
}

void AProtoWorldItem::HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor)
{
	if (!IsValid(ItemData) || !IsValid(ContactingActor))
	{
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("World item contacted for pickup: %s x%d by %s."),
		*ItemData->DisplayName.ToString(),
		Quantity,
		*GetNameSafe(ContactingActor));

	UProtoInventoryComponent* InventoryComponent = ContactingActor->FindComponentByClass<UProtoInventoryComponent>();
	if (!IsValid(InventoryComponent))
	{
		UE_LOG(LogTemp, Warning, TEXT("World item pickup failed for %s: %s has no inventory component."),
			*ItemData->DisplayName.ToString(),
			*GetNameSafe(ContactingActor));
		return;
	}

	if (!InventoryComponent->AddItemWithInstanceData(ItemData, Quantity, ClipAmmo, Condition))
	{
		UE_LOG(LogTemp, Warning, TEXT("World item pickup failed for %s: inventory rejected item."),
			*ItemData->DisplayName.ToString());
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("World item pickup succeeded: %s x%d added to %s."),
		*ItemData->DisplayName.ToString(),
		Quantity,
		*GetNameSafe(ContactingActor));

	if (bOwned)
	{
		const UProtoCrimeData* SourceCrimeData = CrimeData;
		UProtoCrimeFunctionLibrary::ReportCrime(
			this,
			ContactingActor,
			this,
			ResolveWorldItemCrimeOwnerTribe(OwnerTribe, OwnerTribeData, SourceCrimeData),
			ResolveWorldItemWitnessedTheftEvent(WitnessedCrimeEvent.Get(), EventToRecordOnIllegalPickup.Get(), SourceCrimeData),
			ResolveWorldItemUnwitnessedTheftEvent(UnwitnessedCrimeEvent.Get(), SourceCrimeData),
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
		if (UProtoSaveSubsystem* SaveSubsystem = GetGameInstance() ? GetGameInstance()->GetSubsystem<UProtoSaveSubsystem>() : nullptr)
		{
			SaveSubsystem->MarkWorldItemDestroyed(GetWorldStateId());
		}

		Destroy();
	}
}

void AProtoWorldItem::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UProtoWorldRegistrySubsystem* RegistrySubsystem = GetWorld() ? GetWorld()->GetSubsystem<UProtoWorldRegistrySubsystem>() : nullptr)
	{
		RegistrySubsystem->UnregisterWorldItem(this);
	}

	Super::EndPlay(EndPlayReason);
}
