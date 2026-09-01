// Sarillo Creative Co.

#include "UI/PlayerMenu/ProtoInventoryMenu.h"

#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/Player/Components/ProtoCraftingComponent.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Data/Crafting/ProtoCraftingSpecData.h"
#include "Data/Items/ProtoCollectibleData.h"
#include "Data/Items/ProtoArmorData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Items/ProtoProvisionData.h"
#include "Data/Items/ProtoWeaponData.h"
#include "FunctionLibraries/ProtoItemValueFunctionLibrary.h"
#include "UI/PlayerMenu/InventoryMenu/ProtoInventoryEntry.h"
#include "UI/Popups/ProtoConfirmationPopup.h"
#include "UI/Popups/ProtoDropOrMendPopup.h"
#include "UI/Popups/ProtoQuantityPopup.h"
#include "UI/Popups/ProtoQuickSlotPopup.h"
#include "UI/Popups/ProtoReadablePopup.h"
#include "UI/Popups/ProtoRepairSourcePopup.h"
#include "UI/Popups/ProtoUnpackSpecPopup.h"
#include "Kismet/GameplayStatics.h"

namespace
{
bool AreInventoryMenuEntriesSame(const FProtoInventoryEntry& A, const FProtoInventoryEntry& B)
{
	if (A.ItemData != B.ItemData)
	{
		return false;
	}

	if (A.bUnpackedSpec != B.bUnpackedSpec)
	{
		return false;
	}

	if (A.ClipAmmo != B.ClipAmmo)
	{
		return false;
	}

	if (!FMath::IsNearlyEqual(A.Condition, B.Condition, 0.01f))
	{
		return false;
	}

	return true;
}
}

void UProtoInventoryMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(WeaponsButton))
	{
		WeaponsButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleWeaponsButtonClicked);
	}

	if (IsValid(ArmorButton))
	{
		ArmorButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleArmorButtonClicked);
	}

	if (IsValid(ProvisionsButton))
	{
		ProvisionsButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleProvisionsButtonClicked);
	}

	if (IsValid(ResourcesButton))
	{
		ResourcesButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleResourcesButtonClicked);
	}

	if (IsValid(CollectiblesButton))
	{
		CollectiblesButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCollectiblesButtonClicked);
	}
}

void UProtoInventoryMenu::NativeDestruct()
{
	if (IsValid(InventoryComponent))
	{
		InventoryComponent->OnInventoryChanged.RemoveDynamic(this, &ThisClass::HandleInventoryChanged);
	}

	if (IsValid(EquipmentComponent))
	{
		EquipmentComponent->OnEquipmentChanged.RemoveDynamic(this, &ThisClass::HandleEquipmentChanged);
	}

	if (IsValid(ActiveReadablePopup))
	{
		ActiveReadablePopup->RemoveFromParent();
		ActiveReadablePopup = nullptr;
	}

	if (IsValid(ActiveDropOrMendPopup))
	{
		ActiveDropOrMendPopup->RemoveFromParent();
		ActiveDropOrMendPopup = nullptr;
	}

	if (IsValid(ActiveRepairSourcePopup))
	{
		ActiveRepairSourcePopup->RemoveFromParent();
		ActiveRepairSourcePopup = nullptr;
	}

	if (IsValid(ActiveUnpackSpecPopup))
	{
		ActiveUnpackSpecPopup->RemoveFromParent();
		ActiveUnpackSpecPopup = nullptr;
	}

	Super::NativeDestruct();
}

void UProtoInventoryMenu::SetInventoryComponent(UProtoInventoryComponent* NewInventoryComponent)
{
	if (InventoryComponent == NewInventoryComponent)
	{
		RefreshInventory();
		return;
	}

	if (IsValid(InventoryComponent))
	{
		InventoryComponent->OnInventoryChanged.RemoveDynamic(this, &ThisClass::HandleInventoryChanged);
	}

	InventoryComponent = NewInventoryComponent;

	if (IsValid(InventoryComponent))
	{
		InventoryComponent->OnInventoryChanged.AddUniqueDynamic(this, &ThisClass::HandleInventoryChanged);
	}

	RefreshInventory();
}

void UProtoInventoryMenu::SetEquipmentComponent(UProtoEquipmentComponent* NewEquipmentComponent)
{
	if (EquipmentComponent == NewEquipmentComponent)
	{
		RefreshInventory();
		return;
	}

	if (IsValid(EquipmentComponent))
	{
		EquipmentComponent->OnEquipmentChanged.RemoveDynamic(this, &ThisClass::HandleEquipmentChanged);
	}

	EquipmentComponent = NewEquipmentComponent;

	if (IsValid(EquipmentComponent))
	{
		EquipmentComponent->OnEquipmentChanged.AddUniqueDynamic(this, &ThisClass::HandleEquipmentChanged);
	}

	RefreshInventory();
}

void UProtoInventoryMenu::RefreshInventory()
{
	if (!IsValid(InventoryScrollBox))
	{
		return;
	}

	InventoryScrollBox->ClearChildren();

	if (!IsValid(InventoryComponent) || !InventoryEntryClass)
	{
		ClearSelectedInventoryEntry();
		return;
	}

	bool bSelectedItemStillVisible = false;

	for (const FProtoInventoryEntry& InventoryEntry : InventoryComponent->GetItems())
	{
		if (!IsValid(InventoryEntry.ItemData)
			|| !InventoryEntry.ItemData->bShowInInventoryMenu
			|| InventoryEntry.ItemData->ItemCategory != ActiveCategory)
		{
			continue;
		}

		UProtoInventoryEntryWidget* EntryWidget = CreateWidget<UProtoInventoryEntryWidget>(GetOwningPlayer(), InventoryEntryClass);
		if (!IsValid(EntryWidget))
		{
			continue;
		}

		EntryWidget->SetInventoryEntry(InventoryEntry);
		EntryWidget->SetEquipmentComponent(EquipmentComponent);
		EntryWidget->OnEntryClicked.AddUniqueDynamic(this, &ThisClass::HandleInventoryEntryClicked);
		EntryWidget->OnEntryRightClicked.AddUniqueDynamic(this, &ThisClass::HandleInventoryEntryRightClicked);
		EntryWidget->OnEntryHovered.AddUniqueDynamic(this, &ThisClass::HandleInventoryEntryHovered);
		EntryWidget->OnEntryUnhovered.AddUniqueDynamic(this, &ThisClass::HandleInventoryEntryUnhovered);
		if (UScrollBoxSlot* EntrySlot = Cast<UScrollBoxSlot>(InventoryScrollBox->AddChild(EntryWidget)))
		{
			EntrySlot->SetPadding(InventoryEntryPadding);
			EntrySlot->SetHorizontalAlignment(InventoryEntryHorizontalAlignment);
			EntrySlot->SetVerticalAlignment(InventoryEntryVerticalAlignment);
		}

		if (IsValid(SelectedInventoryEntry.ItemData) && AreInventoryMenuEntriesSame(SelectedInventoryEntry, InventoryEntry))
		{
			bSelectedItemStillVisible = true;
			SelectedInventoryEntry = InventoryEntry;
		}
	}

	if (!bSelectedItemStillVisible)
	{
		ResetSelectedItemToEquipped();
	}
	else
	{
		RefreshSelectedItemInfo();
	}
}

void UProtoInventoryMenu::ResetSelectedItemToEquipped()
{
	FProtoInventoryEntry EquippedInventoryEntry;
	if (TryGetEquippedInventoryEntry(EquippedInventoryEntry))
	{
		SetSelectedInventoryEntry(EquippedInventoryEntry);
		return;
	}

	ClearSelectedInventoryEntry();
}

void UProtoInventoryMenu::SetActiveCategory(EProtoItemCategory NewActiveCategory)
{
	if (ActiveCategory == NewActiveCategory)
	{
		return;
	}

	ActiveCategory = NewActiveCategory;
	ResetSelectedItemToEquipped();
	RefreshInventory();
}

void UProtoInventoryMenu::SetSelectedInventoryEntry(const FProtoInventoryEntry& NewSelectedInventoryEntry)
{
	SelectedInventoryEntry = NewSelectedInventoryEntry;
	RefreshSelectedItemInfo();
}

void UProtoInventoryMenu::ClearSelectedInventoryEntry()
{
	SelectedInventoryEntry = FProtoInventoryEntry();
	RefreshSelectedItemInfo();
}

void UProtoInventoryMenu::RefreshSelectedItemInfo()
{
	const UProtoItemData* ItemData = SelectedInventoryEntry.ItemData;

	if (IsValid(SelectedItemImage))
	{
		if (IsValid(ItemData) && IsValid(ItemData->InventoryImage))
		{
			SelectedItemImage->SetBrushFromTexture(ItemData->InventoryImage);
			SelectedItemImage->SetVisibility(ESlateVisibility::HitTestInvisible);
		}
		else
		{
			SelectedItemImage->SetVisibility(ESlateVisibility::Collapsed);
		}
	}

	if (IsValid(SelectedItemWeightText))
	{
		const bool bShowWeight = IsValid(ItemData) && !SelectedInventoryEntry.bUnpackedSpec;
		SelectedItemWeightText->SetText(bShowWeight
			? FText::Format(NSLOCTEXT("ProtoInventoryMenu", "SelectedItemWeightFormat", "WG {0}"), FText::AsNumber(ItemData->Weight))
			: FText::GetEmpty());
		SelectedItemWeightText->SetVisibility(bShowWeight ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}

	if (IsValid(SelectedItemValueText))
	{
		const bool bShowValue = IsValid(ItemData) && !SelectedInventoryEntry.bUnpackedSpec;
		SelectedItemValueText->SetText(bShowValue
			? FText::Format(NSLOCTEXT("ProtoInventoryMenu", "SelectedItemValueFormat", "VAL {0}"), FText::AsNumber(UProtoItemValueFunctionLibrary::CalculateInventoryEntryValue(SelectedInventoryEntry)))
			: FText::GetEmpty());
		SelectedItemValueText->SetVisibility(bShowValue ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}

	if (IsValid(SelectedItemDescriptionText))
	{
		if (const UProtoCollectibleData* CollectibleData = Cast<UProtoCollectibleData>(ItemData);
			IsValid(CollectibleData) && CollectibleData->CollectibleItemType == EProtoCollectibleItemType::Spec)
		{
			SelectedItemDescriptionText->SetText(MakeSpecDescriptionText(CollectibleData, SelectedInventoryEntry.bUnpackedSpec));
		}
		else if (const UProtoProvisionData* ProvisionData = Cast<UProtoProvisionData>(ItemData))
		{
			const FText UseEffectText = ProvisionData->MakeUseEffectText();
			if (!ItemData->Description.IsEmpty() && !UseEffectText.IsEmpty())
			{
				SelectedItemDescriptionText->SetText(FText::Format(
					NSLOCTEXT("ProtoInventoryMenu", "ProvisionDescriptionAndEffectsFormat", "{0}\n\n{1}"),
					ItemData->Description,
					UseEffectText));
			}
			else
			{
				SelectedItemDescriptionText->SetText(!UseEffectText.IsEmpty() ? UseEffectText : ItemData->Description);
			}
		}
		else
		{
			SelectedItemDescriptionText->SetText(IsValid(ItemData) ? ItemData->Description : FText::GetEmpty());
		}
	}
}

bool UProtoInventoryMenu::TryGetEquippedInventoryEntry(FProtoInventoryEntry& OutInventoryEntry) const
{
	if (!IsValid(EquipmentComponent) || !IsValid(InventoryComponent))
	{
		return false;
	}

	for (const FProtoInventoryEntry& InventoryEntry : InventoryComponent->GetItems())
	{
		if (IsValid(InventoryEntry.ItemData)
			&& InventoryEntry.ItemData->bShowInInventoryMenu
			&& InventoryEntry.ItemData->ItemCategory == ActiveCategory
			&& EquipmentComponent->IsItemEquipped(InventoryEntry.ItemData))
		{
			OutInventoryEntry = InventoryEntry;
			return true;
		}
	}

	return false;
}

void UProtoInventoryMenu::ShowDropConfirmation(FProtoInventoryEntry InventoryEntry)
{
	if (!IsValid(InventoryEntry.ItemData) || !InventoryEntry.ItemData->bCanDrop || !DropConfirmationPopupClass)
	{
		return;
	}

	if (IsValid(ActiveDropConfirmationPopup))
	{
		ActiveDropConfirmationPopup->RemoveFromParent();
	}

	PendingDropInventoryEntry = InventoryEntry;
	PendingDropQuantity = FMath::Clamp(PendingDropQuantity, 1, InventoryEntry.Quantity);
	ActiveDropConfirmationPopup = CreateWidget<UProtoConfirmationPopup>(GetOwningPlayer(), DropConfirmationPopupClass);
	if (!IsValid(ActiveDropConfirmationPopup))
	{
		PendingDropInventoryEntry = FProtoInventoryEntry();
		PendingDropQuantity = 1;
		return;
	}

	ActiveDropConfirmationPopup->ConfigurePopup(
		FText::Format(
			NSLOCTEXT("ProtoInventoryMenu", "DropConfirmationMessage", "Are you sure you want to drop {0}?"),
			InventoryEntry.ItemData->DisplayName),
		NSLOCTEXT("ProtoInventoryMenu", "DropConfirmationConfirm", "Yes"),
		NSLOCTEXT("ProtoInventoryMenu", "DropConfirmationCancel", "No"));
	ActiveDropConfirmationPopup->OnConfirmed.AddUniqueDynamic(this, &ThisClass::HandleDropConfirmed);
	ActiveDropConfirmationPopup->OnCanceled.AddUniqueDynamic(this, &ThisClass::HandleDropCanceled);
	ActiveDropConfirmationPopup->AddToViewport(50);
}

void UProtoInventoryMenu::DropPendingInventoryEntry()
{
	if (!IsValid(InventoryComponent) || !IsValid(PendingDropInventoryEntry.ItemData))
	{
		return;
	}

	if (IsValid(EquipmentComponent) && EquipmentComponent->IsItemEquipped(PendingDropInventoryEntry.ItemData))
	{
		if (UProtoWeaponData* WeaponData = Cast<UProtoWeaponData>(PendingDropInventoryEntry.ItemData))
		{
			if (EquipmentComponent->GetEquippedWeaponData() == WeaponData)
			{
				EquipmentComponent->UnequipWeapon();
			}
		}
		else if (UProtoArmorData* ArmorData = Cast<UProtoArmorData>(PendingDropInventoryEntry.ItemData))
		{
			EquipmentComponent->UnequipArmor(ArmorData);
		}
	}

	InventoryComponent->DropInventoryEntry(PendingDropInventoryEntry, PendingDropQuantity);
	PendingDropInventoryEntry = FProtoInventoryEntry();
	PendingDropQuantity = 1;
}

void UProtoInventoryMenu::ShowDropQuantityPopup(FProtoInventoryEntry InventoryEntry)
{
	if (!IsValid(InventoryEntry.ItemData) || InventoryEntry.Quantity <= 1 || !DropQuantityPopupClass)
	{
		PendingDropQuantity = 1;
		ShowDropConfirmation(InventoryEntry);
		return;
	}

	if (IsValid(ActiveDropQuantityPopup))
	{
		ActiveDropQuantityPopup->RemoveFromParent();
	}

	PendingDropInventoryEntry = InventoryEntry;
	ActiveDropQuantityPopup = CreateWidget<UProtoQuantityPopup>(GetOwningPlayer(), DropQuantityPopupClass);
	if (!IsValid(ActiveDropQuantityPopup))
	{
		PendingDropQuantity = InventoryEntry.Quantity;
		ShowDropConfirmation(InventoryEntry);
		return;
	}

	ActiveDropQuantityPopup->ConfigurePopup(
		FText::Format(
			NSLOCTEXT("ProtoInventoryMenu", "DropQuantityTitle", "Drop how many {0}?"),
			InventoryEntry.ItemData->DisplayName),
		1,
		InventoryEntry.Quantity,
		InventoryEntry.Quantity);
	ActiveDropQuantityPopup->OnConfirmed.AddUniqueDynamic(this, &ThisClass::HandleDropQuantityConfirmed);
	ActiveDropQuantityPopup->OnCanceled.AddUniqueDynamic(this, &ThisClass::HandleDropQuantityCanceled);
	ActiveDropQuantityPopup->AddToViewport(100);
}

void UProtoInventoryMenu::ShowDropOrMendPopup(FProtoInventoryEntry InventoryEntry)
{
	const bool bCanAddToQuickSlot = CanAddInventoryEntryToQuickSlot(InventoryEntry);
	if (!DropOrMendPopupClass)
	{
		if (bCanAddToQuickSlot)
		{
			ShowQuickSlotPopup(InventoryEntry);
		}
		else
		{
			ShowDropQuantityPopup(InventoryEntry);
		}
		return;
	}

	const bool bCanMend = IsValid(InventoryComponent)
		&& IsValid(InventoryEntry.ItemData)
		&& InventoryComponent->GetItemCondition(InventoryEntry.ItemData) >= 0.f
		&& CanMendInventoryEntry(InventoryEntry);
	if (!bCanMend && !bCanAddToQuickSlot)
	{
		ShowDropQuantityPopup(InventoryEntry);
		return;
	}

	if (IsValid(ActiveDropOrMendPopup))
	{
		ActiveDropOrMendPopup->RemoveFromParent();
	}

	PendingDropOrMendInventoryEntry = InventoryEntry;
	ActiveDropOrMendPopup = CreateWidget<UProtoDropOrMendPopup>(GetOwningPlayer(), DropOrMendPopupClass);
	if (!IsValid(ActiveDropOrMendPopup))
	{
		PendingDropOrMendInventoryEntry = FProtoInventoryEntry();
		ShowDropQuantityPopup(InventoryEntry);
		return;
	}

	ActiveDropOrMendPopup->ConfigurePopup(bCanMend, bCanAddToQuickSlot);
	ActiveDropOrMendPopup->OnDropSelected.AddUniqueDynamic(this, &ThisClass::HandleDropOrMendDrop);
	ActiveDropOrMendPopup->OnMendSelected.AddUniqueDynamic(this, &ThisClass::HandleDropOrMendMend);
	ActiveDropOrMendPopup->OnAddToSlotSelected.AddUniqueDynamic(this, &ThisClass::HandleDropOrMendAddToSlot);
	ActiveDropOrMendPopup->OnCanceledSelected.AddUniqueDynamic(this, &ThisClass::HandleDropOrMendCanceled);
	ActiveDropOrMendPopup->AddToViewport(100);
}

void UProtoInventoryMenu::ShowQuickSlotPopup(FProtoInventoryEntry InventoryEntry)
{
	if (!CanAddInventoryEntryToQuickSlot(InventoryEntry) || !QuickSlotPopupClass)
	{
		return;
	}

	if (IsValid(ActiveQuickSlotPopup))
	{
		ActiveQuickSlotPopup->RemoveFromParent();
	}

	PendingQuickSlotInventoryEntry = InventoryEntry;
	ActiveQuickSlotPopup = CreateWidget<UProtoQuickSlotPopup>(GetOwningPlayer(), QuickSlotPopupClass);
	if (!IsValid(ActiveQuickSlotPopup))
	{
		PendingQuickSlotInventoryEntry = FProtoInventoryEntry();
		return;
	}

	ActiveQuickSlotPopup->ConfigureQuickSlots(InventoryComponent);
	ActiveQuickSlotPopup->OnSlotSelected.AddUniqueDynamic(this, &ThisClass::HandleQuickSlotSelected);
	ActiveQuickSlotPopup->OnCanceled.AddUniqueDynamic(this, &ThisClass::HandleQuickSlotCanceled);
	ActiveQuickSlotPopup->AddToViewport(100);
}

void UProtoInventoryMenu::ShowRepairSourcePopup(FProtoInventoryEntry InventoryEntry)
{
	if (!IsValid(InventoryComponent) || !RepairSourcePopupClass || !InventoryEntryClass)
	{
		return;
	}

	const TArray<FProtoInventoryEntry> SourceInventoryEntries = InventoryComponent->GetMendSourceEntriesForItem(InventoryEntry);
	if (SourceInventoryEntries.IsEmpty())
	{
		return;
	}

	if (IsValid(ActiveRepairSourcePopup))
	{
		ActiveRepairSourcePopup->RemoveFromParent();
	}

	PendingRepairTargetInventoryEntry = InventoryEntry;
	ActiveRepairSourcePopup = CreateWidget<UProtoRepairSourcePopup>(GetOwningPlayer(), RepairSourcePopupClass);
	if (!IsValid(ActiveRepairSourcePopup))
	{
		PendingRepairTargetInventoryEntry = FProtoInventoryEntry();
		return;
	}

	ActiveRepairSourcePopup->ConfigureRepairSources(SourceInventoryEntries, InventoryEntryClass, EquipmentComponent);
	ActiveRepairSourcePopup->OnSourceSelected.AddUniqueDynamic(this, &ThisClass::HandleRepairSourceSelected);
	ActiveRepairSourcePopup->OnCanceled.AddUniqueDynamic(this, &ThisClass::HandleRepairSourceCanceled);
	ActiveRepairSourcePopup->AddToViewport(100);
}

void UProtoInventoryMenu::ShowReadablePopup(UProtoCollectibleData* CollectibleData)
{
	if (!IsValid(CollectibleData) || !CollectibleData->IsReadable())
	{
		return;
	}

	if (IsValid(CollectibleData->AudioLogSound.Get()))
	{
		UGameplayStatics::PlaySound2D(this, CollectibleData->AudioLogSound.Get());
	}

	if (!ReadablePopupClass || CollectibleData->ReadableBody.IsEmpty())
	{
		return;
	}

	if (IsValid(ActiveReadablePopup))
	{
		ActiveReadablePopup->RemoveFromParent();
	}

	ActiveReadablePopup = CreateWidget<UProtoReadablePopup>(GetOwningPlayer(), ReadablePopupClass);
	if (!IsValid(ActiveReadablePopup))
	{
		return;
	}

	const FText TitleText = !CollectibleData->ReadableTitle.IsEmpty()
		? CollectibleData->ReadableTitle
		: CollectibleData->DisplayName;
	ActiveReadablePopup->ConfigureReadable(TitleText, CollectibleData->ReadableBody);
	ActiveReadablePopup->AddToViewport(100);
}

void UProtoInventoryMenu::ShowUnpackSpecPopup(FProtoInventoryEntry InventoryEntry)
{
	UProtoCollectibleData* CollectibleData = Cast<UProtoCollectibleData>(InventoryEntry.ItemData);
	if (!IsValid(CollectibleData)
		|| CollectibleData->CollectibleItemType != EProtoCollectibleItemType::Spec
		|| InventoryEntry.bUnpackedSpec)
	{
		return;
	}

	if (!UnpackSpecPopupClass)
	{
		TryUnpackSpecInventoryEntry(InventoryEntry);
		return;
	}

	if (IsValid(ActiveUnpackSpecPopup))
	{
		ActiveUnpackSpecPopup->RemoveFromParent();
	}

	PendingUnpackSpecInventoryEntry = InventoryEntry;
	ActiveUnpackSpecPopup = CreateWidget<UProtoUnpackSpecPopup>(GetOwningPlayer(), UnpackSpecPopupClass);
	if (!IsValid(ActiveUnpackSpecPopup))
	{
		PendingUnpackSpecInventoryEntry = FProtoInventoryEntry();
		return;
	}

	ActiveUnpackSpecPopup->ConfigurePopup(CollectibleData->DisplayName);
	ActiveUnpackSpecPopup->OnUnpackSelected.AddUniqueDynamic(this, &ThisClass::HandleUnpackSpecConfirmed);
	ActiveUnpackSpecPopup->OnCanceledSelected.AddUniqueDynamic(this, &ThisClass::HandleUnpackSpecCanceled);
	ActiveUnpackSpecPopup->AddToViewport(100);
}

bool UProtoInventoryMenu::TryUnpackSpecInventoryEntry(const FProtoInventoryEntry& InventoryEntry)
{
	UProtoCollectibleData* CollectibleData = Cast<UProtoCollectibleData>(InventoryEntry.ItemData);
	if (!IsValid(InventoryComponent)
		|| !IsValid(CollectibleData)
		|| CollectibleData->CollectibleItemType != EProtoCollectibleItemType::Spec
		|| !IsValid(CollectibleData->CraftingSpecData.Get()))
	{
		return false;
	}

	UProtoCraftingComponent* CraftingComponent = GetCraftingComponent();
	if (!IsValid(CraftingComponent))
	{
		return false;
	}

	FText FailureReason;
	if (!CraftingComponent->CanUnlockSpec(CollectibleData->CraftingSpecData, FailureReason))
	{
		if (AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(GetOwningPlayer()))
		{
			ProtoPlayerController->QueueGameplayPopupMessage(FailureReason);
		}
		return false;
	}

	if (!InventoryComponent->UnpackSpec(CollectibleData))
	{
		if (AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(GetOwningPlayer()))
		{
			ProtoPlayerController->QueueGameplayPopupMessage(NSLOCTEXT("ProtoInventoryMenu", "SpecAlreadyUnpacked", "Spec already unpacked."));
		}
		return false;
	}

	CraftingComponent->UnlockSpec(CollectibleData->CraftingSpecData);

	FProtoInventoryEntry UnpackedEntry;
	for (const FProtoInventoryEntry& CurrentEntry : InventoryComponent->GetItems())
	{
		if (CurrentEntry.ItemData == CollectibleData && CurrentEntry.bUnpackedSpec)
		{
			UnpackedEntry = CurrentEntry;
			break;
		}
	}

	RefreshInventory();
	if (IsValid(UnpackedEntry.ItemData))
	{
		SetSelectedInventoryEntry(UnpackedEntry);
	}
	return true;
}

UProtoCraftingComponent* UProtoInventoryMenu::GetCraftingComponent() const
{
	AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(GetOwningPlayer());
	AProtoPlayerState* ProtoPlayerState = IsValid(ProtoPlayerController)
		? ProtoPlayerController->GetPlayerState<AProtoPlayerState>()
		: nullptr;

	return IsValid(ProtoPlayerState) ? ProtoPlayerState->GetCraftingComponent() : nullptr;
}

FText UProtoInventoryMenu::MakeSpecDescriptionText(const UProtoCollectibleData* CollectibleData, bool bUnpackedSpec) const
{
	if (!IsValid(CollectibleData))
	{
		return FText::GetEmpty();
	}

	if (!bUnpackedSpec)
	{
		if (IsValid(CollectibleData->CraftingSpecData.Get()) && !CollectibleData->CraftingSpecData->PackagedDescription.IsEmpty())
		{
			return CollectibleData->CraftingSpecData->PackagedDescription;
		}

		return NSLOCTEXT("ProtoInventoryMenu", "DefaultPackagedSpecDescription", "UNPACK this spec.");
	}

	if (IsValid(CollectibleData->CraftingSpecData.Get()))
	{
		return CollectibleData->CraftingSpecData->MakeRecipeText();
	}

	return CollectibleData->Description;
}

bool UProtoInventoryMenu::TryMendInventoryEntry(const FProtoInventoryEntry& InventoryEntry)
{
	if (!IsValid(InventoryComponent) || !IsValid(EquipmentComponent) || !IsValid(InventoryEntry.ItemData))
	{
		return false;
	}

	UProtoProvisionData* MenderProvisionData = InventoryComponent->FindMenderProvisionForItem(InventoryEntry.ItemData);
	const bool bMended = IsValid(MenderProvisionData)
		? InventoryComponent->UseMenderProvisionOnItem(MenderProvisionData, InventoryEntry.ItemData)
		: InventoryComponent->UseSimilarItemToMend(InventoryEntry);
	if (!bMended)
	{
		return false;
	}

	FProtoInventoryEntry UpdatedEntry;
	if (InventoryComponent->GetInventoryEntry(InventoryEntry.ItemData, UpdatedEntry))
	{
		if (UProtoWeaponData* WeaponData = Cast<UProtoWeaponData>(UpdatedEntry.ItemData))
		{
			if (EquipmentComponent->GetEquippedWeaponData() == WeaponData)
			{
				EquipmentComponent->EquipWeaponFromInventoryEntry(UpdatedEntry);
			}
		}
		else if (UProtoArmorData* ArmorData = Cast<UProtoArmorData>(UpdatedEntry.ItemData))
		{
			if (EquipmentComponent->IsItemEquipped(ArmorData))
			{
				EquipmentComponent->EquipArmorFromInventoryEntry(UpdatedEntry);
			}
		}
	}

	RefreshInventory();
	return true;
}

bool UProtoInventoryMenu::TryMendInventoryEntryWithSource(
	const FProtoInventoryEntry& TargetInventoryEntry,
	const FProtoInventoryEntry& SourceInventoryEntry)
{
	if (!IsValid(InventoryComponent) || !IsValid(EquipmentComponent) || !IsValid(TargetInventoryEntry.ItemData) || !IsValid(SourceInventoryEntry.ItemData))
	{
		return false;
	}

	bool bMended = false;
	if (UProtoProvisionData* ProvisionData = Cast<UProtoProvisionData>(SourceInventoryEntry.ItemData))
	{
		bMended = InventoryComponent->UseMenderProvisionOnItem(ProvisionData, TargetInventoryEntry.ItemData);
	}
	else
	{
		bMended = InventoryComponent->UseSimilarItemToMendWithSource(TargetInventoryEntry, SourceInventoryEntry);
	}

	if (!bMended)
	{
		return false;
	}

	FProtoInventoryEntry UpdatedEntry;
	if (InventoryComponent->GetInventoryEntry(TargetInventoryEntry.ItemData, UpdatedEntry))
	{
		if (UProtoWeaponData* WeaponData = Cast<UProtoWeaponData>(UpdatedEntry.ItemData))
		{
			if (EquipmentComponent->GetEquippedWeaponData() == WeaponData)
			{
				EquipmentComponent->EquipWeaponFromInventoryEntry(UpdatedEntry);
			}
		}
		else if (UProtoArmorData* ArmorData = Cast<UProtoArmorData>(UpdatedEntry.ItemData))
		{
			if (EquipmentComponent->IsItemEquipped(ArmorData))
			{
				EquipmentComponent->EquipArmorFromInventoryEntry(UpdatedEntry);
			}
		}
	}

	RefreshInventory();
	return true;
}

bool UProtoInventoryMenu::CanMendInventoryEntry(const FProtoInventoryEntry& InventoryEntry) const
{
	return IsValid(InventoryComponent)
		&& IsValid(InventoryEntry.ItemData)
		&& !InventoryComponent->GetMendSourceEntriesForItem(InventoryEntry).IsEmpty();
}

bool UProtoInventoryMenu::CanAddInventoryEntryToQuickSlot(const FProtoInventoryEntry& InventoryEntry) const
{
	if (!IsValid(InventoryComponent)
		|| !IsValid(InventoryEntry.ItemData)
		|| InventoryEntry.Quantity <= 0
		|| !InventoryEntry.ItemData->bShowInInventoryMenu)
	{
		return false;
	}

	return IsValid(Cast<UProtoWeaponData>(InventoryEntry.ItemData))
		|| IsValid(Cast<UProtoProvisionData>(InventoryEntry.ItemData));
}

void UProtoInventoryMenu::HandleWeaponsButtonClicked()
{
	SetActiveCategory(EProtoItemCategory::Weapon);
}

void UProtoInventoryMenu::HandleArmorButtonClicked()
{
	SetActiveCategory(EProtoItemCategory::Armor);
}

void UProtoInventoryMenu::HandleProvisionsButtonClicked()
{
	SetActiveCategory(EProtoItemCategory::Provision);
}

void UProtoInventoryMenu::HandleResourcesButtonClicked()
{
	SetActiveCategory(EProtoItemCategory::Resource);
}

void UProtoInventoryMenu::HandleCollectiblesButtonClicked()
{
	SetActiveCategory(EProtoItemCategory::Collectible);
}

void UProtoInventoryMenu::HandleInventoryChanged()
{
	RefreshInventory();
}

void UProtoInventoryMenu::HandleEquipmentChanged()
{
	RefreshInventory();
}

void UProtoInventoryMenu::HandleInventoryEntryClicked(FProtoInventoryEntry InventoryEntry)
{
	if (UProtoWeaponData* WeaponData = Cast<UProtoWeaponData>(InventoryEntry.ItemData))
	{
		if (IsValid(EquipmentComponent))
		{
			if (EquipmentComponent->GetEquippedWeaponData() == WeaponData)
			{
				EquipmentComponent->UnequipWeapon();
			}
			else
			{
				EquipmentComponent->EquipWeaponFromInventoryEntry(InventoryEntry);
			}
		}
	}
	else if (UProtoArmorData* ArmorData = Cast<UProtoArmorData>(InventoryEntry.ItemData))
	{
		if (IsValid(EquipmentComponent))
		{
			if (EquipmentComponent->IsItemEquipped(ArmorData))
			{
				EquipmentComponent->UnequipArmor(ArmorData);
			}
			else
			{
				EquipmentComponent->EquipArmor(ArmorData);
			}
		}
	}
	else if (UProtoProvisionData* ProvisionData = Cast<UProtoProvisionData>(InventoryEntry.ItemData))
	{
		if (IsValid(InventoryComponent))
		{
			if (ProvisionData->MenderType == EProtoProvisionMenderType::None)
			{
				InventoryComponent->UseProvision(ProvisionData);
			}
		}
	}
	else if (UProtoCollectibleData* CollectibleData = Cast<UProtoCollectibleData>(InventoryEntry.ItemData))
	{
		if (CollectibleData->CollectibleItemType != EProtoCollectibleItemType::Spec)
		{
			ShowReadablePopup(CollectibleData);
		}
	}

	if (IsValid(InventoryEntry.ItemData))
	{
		UE_LOG(LogTemp, Log, TEXT("Inventory menu selected item: %s."), *InventoryEntry.ItemData->DisplayName.ToString());
	}
}

void UProtoInventoryMenu::HandleInventoryEntryRightClicked(FProtoInventoryEntry InventoryEntry)
{
	if (!IsValid(InventoryEntry.ItemData))
	{
		return;
	}

	if (UProtoCollectibleData* CollectibleData = Cast<UProtoCollectibleData>(InventoryEntry.ItemData);
		IsValid(CollectibleData) && CollectibleData->CollectibleItemType == EProtoCollectibleItemType::Spec)
	{
		ShowUnpackSpecPopup(InventoryEntry);
		return;
	}

	if (!IsValid(InventoryComponent) || !InventoryComponent->CanDropInventoryEntry(InventoryEntry))
	{
		return;
	}

	if (IsValid(InventoryEntry.ItemData)
		&& (IsValid(Cast<UProtoWeaponData>(InventoryEntry.ItemData))
			|| IsValid(Cast<UProtoArmorData>(InventoryEntry.ItemData))
			|| IsValid(Cast<UProtoProvisionData>(InventoryEntry.ItemData))))
	{
		ShowDropOrMendPopup(InventoryEntry);
		return;
	}

	ShowDropQuantityPopup(InventoryEntry);
}

void UProtoInventoryMenu::HandleInventoryEntryHovered(FProtoInventoryEntry InventoryEntry)
{
	SetSelectedInventoryEntry(InventoryEntry);
}

void UProtoInventoryMenu::HandleInventoryEntryUnhovered(FProtoInventoryEntry InventoryEntry)
{
	if (SelectedInventoryEntry.ItemData == InventoryEntry.ItemData)
	{
		ResetSelectedItemToEquipped();
	}
}

void UProtoInventoryMenu::HandleDropConfirmed()
{
	DropPendingInventoryEntry();
	ActiveDropConfirmationPopup = nullptr;
}

void UProtoInventoryMenu::HandleDropCanceled()
{
	PendingDropInventoryEntry = FProtoInventoryEntry();
	PendingDropQuantity = 1;
	ActiveDropConfirmationPopup = nullptr;
}

void UProtoInventoryMenu::HandleDropQuantityConfirmed(int32 Quantity)
{
	PendingDropQuantity = FMath::Max(1, Quantity);
	ActiveDropQuantityPopup = nullptr;
	ShowDropConfirmation(PendingDropInventoryEntry);
}

void UProtoInventoryMenu::HandleDropQuantityCanceled()
{
	PendingDropInventoryEntry = FProtoInventoryEntry();
	PendingDropQuantity = 1;
	ActiveDropQuantityPopup = nullptr;
}

void UProtoInventoryMenu::HandleDropOrMendDrop()
{
	ShowDropQuantityPopup(PendingDropOrMendInventoryEntry);
	PendingDropOrMendInventoryEntry = FProtoInventoryEntry();
	ActiveDropOrMendPopup = nullptr;
}

void UProtoInventoryMenu::HandleDropOrMendMend()
{
	ShowRepairSourcePopup(PendingDropOrMendInventoryEntry);
	PendingDropOrMendInventoryEntry = FProtoInventoryEntry();
	ActiveDropOrMendPopup = nullptr;
}

void UProtoInventoryMenu::HandleDropOrMendAddToSlot()
{
	ShowQuickSlotPopup(PendingDropOrMendInventoryEntry);
	PendingDropOrMendInventoryEntry = FProtoInventoryEntry();
	ActiveDropOrMendPopup = nullptr;
}

void UProtoInventoryMenu::HandleDropOrMendCanceled()
{
	PendingDropOrMendInventoryEntry = FProtoInventoryEntry();
	ActiveDropOrMendPopup = nullptr;
}

void UProtoInventoryMenu::HandleRepairSourceSelected(FProtoInventoryEntry SourceInventoryEntry)
{
	TryMendInventoryEntryWithSource(PendingRepairTargetInventoryEntry, SourceInventoryEntry);
	PendingRepairTargetInventoryEntry = FProtoInventoryEntry();
	ActiveRepairSourcePopup = nullptr;
}

void UProtoInventoryMenu::HandleRepairSourceCanceled()
{
	PendingRepairTargetInventoryEntry = FProtoInventoryEntry();
	ActiveRepairSourcePopup = nullptr;
}

void UProtoInventoryMenu::HandleQuickSlotSelected(int32 SlotIndex)
{
	if (IsValid(InventoryComponent) && IsValid(PendingQuickSlotInventoryEntry.ItemData))
	{
		InventoryComponent->SetQuickSlot(SlotIndex, PendingQuickSlotInventoryEntry.ItemData);
	}

	PendingQuickSlotInventoryEntry = FProtoInventoryEntry();
	ActiveQuickSlotPopup = nullptr;
}

void UProtoInventoryMenu::HandleQuickSlotCanceled()
{
	PendingQuickSlotInventoryEntry = FProtoInventoryEntry();
	ActiveQuickSlotPopup = nullptr;
}

void UProtoInventoryMenu::HandleUnpackSpecConfirmed()
{
	TryUnpackSpecInventoryEntry(PendingUnpackSpecInventoryEntry);
	PendingUnpackSpecInventoryEntry = FProtoInventoryEntry();
	ActiveUnpackSpecPopup = nullptr;
}

void UProtoInventoryMenu::HandleUnpackSpecCanceled()
{
	PendingUnpackSpecInventoryEntry = FProtoInventoryEntry();
	ActiveUnpackSpecPopup = nullptr;
}
