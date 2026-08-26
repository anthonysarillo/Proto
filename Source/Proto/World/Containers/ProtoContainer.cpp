// Sarillo Creative Co.

#include "World/Containers/ProtoContainer.h"

#include "Characters/Components/ProtoInventoryComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactableData.h"
#include "Contact/ProtoContactTypes.h"
#include "Data/Vendors/ProtoVendorData.h"
#include "World/Vendors/ProtoVendorComponent.h"

AProtoContainer::AProtoContainer()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>("SceneRoot");
	SetRootComponent(SceneRoot);

	ContainerMesh = CreateDefaultSubobject<UStaticMeshComponent>("ContainerMesh");
	ContainerMesh->SetupAttachment(SceneRoot);
	ContainerMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	ContainerMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactCollision = CreateDefaultSubobject<UBoxComponent>("ContactCollision");
	ContactCollision->SetupAttachment(SceneRoot);
	ContactCollision->SetBoxExtent(FVector(60.f, 60.f, 60.f));
	ContactCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ContactCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	ContactCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	InventoryComponent = CreateDefaultSubobject<UProtoInventoryComponent>("InventoryComponent");
	ContactableComponent = CreateDefaultSubobject<UProtoContactableComponent>("ContactableComponent");
	VendorComponent = CreateDefaultSubobject<UProtoVendorComponent>("VendorComponent");
}

void AProtoContainer::BeginPlay()
{
	Super::BeginPlay();

	if (IsValid(InventoryComponent))
	{
		InventoryComponent->OnInventoryChanged.AddUniqueDynamic(this, &ThisClass::HandleInventoryChanged);
		InventoryComponent->OnCurrencyChanged.AddUniqueDynamic(this, &ThisClass::HandleCurrencyChanged);
	}

	if (IsValid(VendorComponent))
	{
		VendorComponent->SetVendorData(VendorData, true);
	}

	RefreshContactState();
}

void AProtoContainer::RefreshContactState()
{
	if (!IsValid(ContactableComponent))
	{
		return;
	}

	ContactableComponent->ApplyContactableData();

	const bool bHasLoot = IsValid(InventoryComponent) && InventoryComponent->HasLoot();
	if (!bHasLoot)
	{
		const FText ContactName = ContactableComponent->GetDisplayName().IsEmpty()
			? DisplayName
			: ContactableComponent->GetDisplayName();
		ContactableComponent->SetRuntimeContactInfo(
			EProtoContactableType::Container,
			ContactName,
			FText::GetEmpty(),
			FText::GetEmpty(),
			false);
		return;
	}

	if (!IsValid(ContactableComponent->GetContactableData()))
	{
		ContactableComponent->SetRuntimeContactInfo(
			EProtoContactableType::Container,
			DisplayName,
			OpenActionText,
			FText::GetEmpty(),
			true);
	}
}

FName AProtoContainer::GetWorldStateId() const
{
	return WorldStateId.IsNone() ? GetFName() : WorldStateId;
}

FProtoSavedContainerActorState AProtoContainer::MakeContainerSaveData() const
{
	FProtoSavedContainerActorState SaveData;
	SaveData.WorldStateId = GetWorldStateId();
	if (IsValid(InventoryComponent))
	{
		SaveData.InventoryState = InventoryComponent->MakeSaveData();
	}
	return SaveData;
}

void AProtoContainer::ApplyContainerSaveData(const FProtoSavedContainerActorState& SaveData)
{
	if (IsValid(InventoryComponent))
	{
		InventoryComponent->ApplySaveData(SaveData.InventoryState);
	}
	RefreshContactState();
}

void AProtoContainer::HandleInventoryChanged()
{
	RefreshContactState();
}

void AProtoContainer::HandleCurrencyChanged(int32 NewCurrency)
{
	(void)NewCurrency;
	RefreshContactState();
}
