// Sarillo Creative Co.

#include "World/Containers/ProtoContainer.h"

#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactableData.h"
#include "Contact/ProtoContactTypes.h"
#include "Data/Vendors/ProtoVendorData.h"
#include "Data/Loot/ProtoLootTableData.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "World/Access/ProtoAccessComponent.h"
#include "World/Vendors/ProtoVendorComponent.h"

namespace
{
int32 GetCurrentPlayerLevelForContainer(const UWorld* World)
{
	const APlayerController* PlayerController = IsValid(World) ? World->GetFirstPlayerController() : nullptr;
	const AProtoPlayerState* PlayerState = IsValid(PlayerController) ? PlayerController->GetPlayerState<AProtoPlayerState>() : nullptr;
	const UProtoProgressionComponent* ProgressionComponent = IsValid(PlayerState) ? PlayerState->GetProgressionComponent() : nullptr;
	return IsValid(ProgressionComponent) ? ProgressionComponent->GetPlayerLevel() : 1;
}
}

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
	AccessComponent = CreateDefaultSubobject<UProtoAccessComponent>("AccessComponent");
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

	if (IsValid(AccessComponent))
	{
		AccessComponent->SetAccessData(AccessData, true);
	}

	ApplyLootTables();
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
	const bool bIsVendor = IsValid(VendorComponent) && VendorComponent->IsVendorEnabled();
	if (!bHasLoot && !bIsVendor)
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
		FText ActionText = OpenActionText;
		FText DetailText = FText::GetEmpty();
		if (IsValid(AccessComponent))
		{
			if (AccessComponent->ShouldShowIllegalPrompt() && !AccessComponent->GetIllegalActionText().IsEmpty())
			{
				ActionText = AccessComponent->GetIllegalActionText();
			}

			DetailText = AccessComponent->GetPromptDetailText();
		}

		ContactableComponent->SetRuntimeContactInfo(
			EProtoContactableType::Container,
			DisplayName,
			ActionText,
			DetailText,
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
	if (IsValid(AccessComponent))
	{
		SaveData.AccessState = AccessComponent->MakeSaveData();
	}
	if (IsValid(VendorComponent))
	{
		SaveData.VendorState = VendorComponent->MakeSaveData();
	}
	return SaveData;
}

void AProtoContainer::ApplyContainerSaveData(const FProtoSavedContainerActorState& SaveData)
{
	if (IsValid(InventoryComponent))
	{
		InventoryComponent->ApplySaveData(SaveData.InventoryState);
	}
	if (IsValid(AccessComponent))
	{
		AccessComponent->ApplySaveData(SaveData.AccessState);
	}
	if (IsValid(VendorComponent))
	{
		VendorComponent->ApplySaveData(SaveData.VendorState);
	}
	bLootTablesApplied = true;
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

void AProtoContainer::ApplyLootTables()
{
	if (bLootTablesApplied || !IsValid(InventoryComponent))
	{
		return;
	}

	const int32 PlayerLevel = GetCurrentPlayerLevelForContainer(GetWorld());
	TArray<UProtoLootTableData*> LootTableData;
	LootTableData.Reserve(LootTables.Num());
	for (const TObjectPtr<UProtoLootTableData>& LootTable : LootTables)
	{
		if (IsValid(LootTable.Get()))
		{
			LootTableData.Add(LootTable.Get());
		}
	}
	UProtoLootTableData::AddLootTablesToInventory(InventoryComponent, LootTableData, PlayerLevel);

	bLootTablesApplied = true;
}
