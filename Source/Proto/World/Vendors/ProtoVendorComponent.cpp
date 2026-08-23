// Sarillo Creative Co.

#include "World/Vendors/ProtoVendorComponent.h"

#include "Characters/Components/ProtoInventoryComponent.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Vendors/ProtoVendorData.h"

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
	bStartingStockApplied = true;

	UE_LOG(LogTemp, Log, TEXT("Vendor %s applied starting stock from %s."),
		*GetNameSafe(GetOwner()),
		*GetNameSafe(VendorData));
}

bool UProtoVendorComponent::RestockVendor(bool bForce)
{
	if (!IsVendorEnabled() || !VendorData->bCanRestock)
	{
		return false;
	}

	UWorld* World = GetWorld();
	const float CurrentTimeSeconds = IsValid(World) ? World->GetTimeSeconds() : 0.f;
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

	if (VendorData->RestockCurrency > 0)
	{
		InventoryComponent->AddCurrency(VendorData->RestockCurrency);
	}

	AddVendorEntriesToInventory(VendorData->RestockInventory);
	LastRestockTimeSeconds = CurrentTimeSeconds;
	OnVendorRestocked.Broadcast();

	UE_LOG(LogTemp, Log, TEXT("Vendor %s restocked from %s."),
		*GetNameSafe(GetOwner()),
		*GetNameSafe(VendorData));
	return true;
}

bool UProtoVendorComponent::IsVendorEnabled() const
{
	return IsValid(VendorData);
}

bool UProtoVendorComponent::CanBuyItemFromPlayer(const UProtoItemData* ItemData) const
{
	if (!IsVendorEnabled() || !IsValid(ItemData))
	{
		return false;
	}

	return VendorData->AllowedSellCategories.Contains(ItemData->ItemCategory);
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
