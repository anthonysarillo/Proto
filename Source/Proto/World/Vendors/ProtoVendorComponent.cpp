// Sarillo Creative Co.

#include "World/Vendors/ProtoVendorComponent.h"

#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Loot/ProtoLootTableData.h"
#include "Data/Vendors/ProtoVendorData.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Subsystems/ProtoTimeSubsystem.h"

UProtoVendorComponent::UProtoVendorComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoVendorComponent::BeginPlay()
{
	Super::BeginPlay();

	if (bApplyStartingStockOnBeginPlay)
	{
		ApplyVendorData();
	}

	if (bRestockOnBeginPlay)
	{
		RestockVendor(true);
	}
}

void UProtoVendorComponent::ApplyVendorData()
{
	if (!IsVendorEnabled() || bStartingStockApplied)
	{
		return;
	}

	UProtoInventoryComponent* InventoryComponent = GetOwnerInventory();
	if (!IsValid(InventoryComponent))
	{
		UE_LOG(LogTemp, Warning, TEXT("Vendor %s could not apply starting stock: owner has no inventory component."), *GetNameSafe(GetOwner()));
		return;
	}

	if (VendorData->StartingCurrency > 0)
	{
		InventoryComponent->AddCurrency(VendorData->StartingCurrency);
	}

	AddVendorEntriesToInventory(VendorData->StartingInventory);
	AddLootTablesToInventory(VendorData->StartingLootTables);
	bStartingStockApplied = true;
	LastRestockTimeSeconds = GetCurrentGameSeconds();

	UE_LOG(LogTemp, Log, TEXT("Vendor %s applied starting stock from %s."),
		*GetNameSafe(GetOwner()),
		*GetNameSafe(VendorData));
}

void UProtoVendorComponent::SetVendorData(UProtoVendorData* NewVendorData, bool bApplyNow)
{
	if (VendorData != NewVendorData)
	{
		VendorData = NewVendorData;
		bStartingStockApplied = false;
		LastRestockTimeSeconds = -1.f;
	}

	if (bApplyNow)
	{
		ApplyVendorData();
	}
}

bool UProtoVendorComponent::RestockVendor(bool bForce)
{
	if (!IsVendorEnabled() || !VendorData->bCanRestock)
	{
		return false;
	}

	const float CurrentTimeSeconds = GetCurrentGameSeconds();
	if (!bForce && LastRestockTimeSeconds >= 0.f)
	{
		const float ElapsedSeconds = CurrentTimeSeconds - LastRestockTimeSeconds;
		if (ElapsedSeconds < VendorData->RestockIntervalSeconds)
		{
			return false;
		}
	}

	UProtoInventoryComponent* InventoryComponent = GetOwnerInventory();
	if (!IsValid(InventoryComponent))
	{
		return false;
	}

	if (VendorData->RestockCurrency > InventoryComponent->GetCurrency())
	{
		InventoryComponent->AddCurrency(VendorData->RestockCurrency - InventoryComponent->GetCurrency());
	}

	TopUpVendorEntriesInInventory(VendorData->RestockInventory);
	AddLootTablesToInventory(VendorData->RestockLootTables);
	LastRestockTimeSeconds = CurrentTimeSeconds;
	OnVendorRestocked.Broadcast();

	UE_LOG(LogTemp, Log, TEXT("Vendor %s restocked from %s."),
		*GetNameSafe(GetOwner()),
		*GetNameSafe(VendorData));
	return true;
}

FProtoSavedVendorState UProtoVendorComponent::MakeSaveData() const
{
	FProtoSavedVendorState SaveData;
	SaveData.bStartingStockApplied = bStartingStockApplied;
	SaveData.LastRestockTimeSeconds = LastRestockTimeSeconds;
	return SaveData;
}

void UProtoVendorComponent::ApplySaveData(const FProtoSavedVendorState& SaveData)
{
	bStartingStockApplied = SaveData.bStartingStockApplied;
	LastRestockTimeSeconds = SaveData.LastRestockTimeSeconds;
}

bool UProtoVendorComponent::IsVendorEnabled() const
{
	return IsValid(VendorData);
}

UProtoInventoryComponent* UProtoVendorComponent::GetOwnerInventory() const
{
	return IsValid(GetOwner()) ? GetOwner()->FindComponentByClass<UProtoInventoryComponent>() : nullptr;
}

void UProtoVendorComponent::AddVendorEntriesToInventory(const TArray<FProtoVendorInventoryEntry>& Entries) const
{
	UProtoInventoryComponent* InventoryComponent = GetOwnerInventory();
	if (!IsValid(InventoryComponent))
	{
		return;
	}

	for (const FProtoVendorInventoryEntry& Entry : Entries)
	{
		if (IsValid(Entry.ItemData) && Entry.Quantity > 0)
		{
			InventoryComponent->AddItem(Entry.ItemData, Entry.Quantity);
		}
	}
}

void UProtoVendorComponent::TopUpVendorEntriesInInventory(const TArray<FProtoVendorInventoryEntry>& Entries) const
{
	UProtoInventoryComponent* InventoryComponent = GetOwnerInventory();
	if (!IsValid(InventoryComponent))
	{
		return;
	}

	for (const FProtoVendorInventoryEntry& Entry : Entries)
	{
		if (!IsValid(Entry.ItemData) || Entry.Quantity <= 0)
		{
			continue;
		}

		const int32 ExistingQuantity = CountInventoryQuantity(Entry.ItemData);
		if (ExistingQuantity < Entry.Quantity)
		{
			InventoryComponent->AddItem(Entry.ItemData, Entry.Quantity - ExistingQuantity);
		}
	}
}

void UProtoVendorComponent::AddLootTablesToInventory(const TArray<TObjectPtr<UProtoLootTableData>>& LootTables) const
{
	UProtoInventoryComponent* InventoryComponent = GetOwnerInventory();
	if (!IsValid(InventoryComponent))
	{
		return;
	}

	const int32 PlayerLevel = GetCurrentPlayerLevel();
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
}

int32 UProtoVendorComponent::CountInventoryQuantity(UProtoItemData* ItemData) const
{
	const UProtoInventoryComponent* InventoryComponent = GetOwnerInventory();
	if (!IsValid(InventoryComponent) || !IsValid(ItemData))
	{
		return 0;
	}

	int32 Quantity = 0;
	for (const FProtoInventoryEntry& InventoryEntry : InventoryComponent->GetItems())
	{
		if (InventoryEntry.ItemData == ItemData && InventoryEntry.Quantity > 0)
		{
			Quantity += InventoryEntry.Quantity;
		}
	}

	return Quantity;
}

float UProtoVendorComponent::GetCurrentGameSeconds() const
{
	const UWorld* World = GetWorld();
	if (!IsValid(World))
	{
		return 0.f;
	}

	if (const UProtoTimeSubsystem* TimeSubsystem = World->GetSubsystem<UProtoTimeSubsystem>())
	{
		return TimeSubsystem->GetTotalGameSeconds();
	}

	return World->GetTimeSeconds();
}

int32 UProtoVendorComponent::GetCurrentPlayerLevel() const
{
	const UWorld* World = GetWorld();
	const APlayerController* PlayerController = IsValid(World) ? World->GetFirstPlayerController() : nullptr;
	const AProtoPlayerState* PlayerState = IsValid(PlayerController) ? PlayerController->GetPlayerState<AProtoPlayerState>() : nullptr;
	const UProtoProgressionComponent* ProgressionComponent = IsValid(PlayerState) ? PlayerState->GetProgressionComponent() : nullptr;
	return IsValid(ProgressionComponent) ? ProgressionComponent->GetPlayerLevel() : 1;
}
