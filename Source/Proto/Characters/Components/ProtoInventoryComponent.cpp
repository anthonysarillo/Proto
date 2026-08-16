// Sarillo Creative Co.

#include "Characters/Components/ProtoInventoryComponent.h"

#include "Characters/ProtoCharacter.h"
#include "Data/Items/ProtoItemData.h"

UProtoInventoryComponent::UProtoInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	OwningCharacter = Cast<AProtoCharacter>(GetOwner());
	BroadcastInventoryChanged();
}

bool UProtoInventoryComponent::AddItem(UProtoItemData* ItemData, int32 Quantity)
{
	if (!IsValid(ItemData) || Quantity <= 0)
	{
		return false;
	}

	const int32 ExistingIndex = FindItemIndex(ItemData);
	if (Items.IsValidIndex(ExistingIndex))
	{
		Items[ExistingIndex].Quantity += Quantity;
	}
	else
	{
		FProtoInventoryEntry NewEntry;
		NewEntry.ItemData = ItemData;
		NewEntry.Quantity = Quantity;
		Items.Add(NewEntry);
	}

	BroadcastInventoryChanged();

	UE_LOG(LogTemp, Log, TEXT("Inventory added %s x%d. Backpack=%.2f/%.2f."),
		*ItemData->DisplayName.ToString(),
		Quantity,
		Backpack,
		BackpackMax);

	return true;
}

bool UProtoInventoryComponent::RemoveItem(UProtoItemData* ItemData, int32 Quantity)
{
	if (!IsValid(ItemData) || Quantity <= 0)
	{
		return false;
	}

	const int32 ExistingIndex = FindItemIndex(ItemData);
	if (!Items.IsValidIndex(ExistingIndex) || Items[ExistingIndex].Quantity < Quantity)
	{
		return false;
	}

	Items[ExistingIndex].Quantity -= Quantity;
	if (Items[ExistingIndex].Quantity <= 0)
	{
		Items.RemoveAt(ExistingIndex);
	}

	BroadcastInventoryChanged();
	return true;
}

void UProtoInventoryComponent::SetBackpackMax(float NewBackpackMax)
{
	BackpackMax = FMath::Max(0.f, NewBackpackMax);
	BroadcastInventoryChanged();
}

void UProtoInventoryComponent::RecalculateBackpack()
{
	float NewBackpack = 0.f;
	for (const FProtoInventoryEntry& Entry : Items)
	{
		if (IsValid(Entry.ItemData) && Entry.Quantity > 0)
		{
			NewBackpack += Entry.ItemData->Weight * static_cast<float>(Entry.Quantity);
		}
	}

	Backpack = NewBackpack;
}

void UProtoInventoryComponent::BroadcastInventoryChanged()
{
	RecalculateBackpack();
	OnInventoryChanged.Broadcast();
	OnBackpackChanged.Broadcast(Backpack, BackpackMax);

	if (IsValid(OwningCharacter))
	{
		OwningCharacter->HandleBackpackChanged(Backpack, BackpackMax);
	}
}

int32 UProtoInventoryComponent::FindItemIndex(UProtoItemData* ItemData) const
{
	if (!IsValid(ItemData))
	{
		return INDEX_NONE;
	}

	for (int32 Index = 0; Index < Items.Num(); ++Index)
	{
		if (Items[Index].ItemData == ItemData)
		{
			return Index;
		}
	}

	return INDEX_NONE;
}
