// Sarillo Creative Co.

#include "Characters/Player/Components/ProtoCraftingComponent.h"

#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Data/Crafting/ProtoCraftingSpecData.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "Data/Items/ProtoItemData.h"

UProtoCraftingComponent::UProtoCraftingComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoCraftingComponent::BeginPlay()
{
	Super::BeginPlay();
	ApplyStartingUnlockedSpecs();
}

void UProtoCraftingComponent::InitializeCraftingDependencies(UProtoHumanComponent* NewHumanComponent, UProtoTalentComponent* NewTalentComponent)
{
	HumanComponent = NewHumanComponent;
	TalentComponent = NewTalentComponent;
}

TArray<UProtoCraftingSpecData*> UProtoCraftingComponent::GetUnlockedSpecs() const
{
	TArray<UProtoCraftingSpecData*> Specs;
	for (const TObjectPtr<UProtoCraftingSpecData>& SpecDataPtr : UnlockedSpecs)
	{
		UProtoCraftingSpecData* SpecData = SpecDataPtr.Get();
		if (IsValid(SpecData))
		{
			Specs.Add(SpecData);
		}
	}

	return Specs;
}

bool UProtoCraftingComponent::IsSpecUnlocked(UProtoCraftingSpecData* SpecData) const
{
	return IsValid(SpecData) && UnlockedSpecs.Contains(SpecData);
}

bool UProtoCraftingComponent::CanUnlockSpec(UProtoCraftingSpecData* SpecData, FText& OutFailureReason) const
{
	if (!IsValid(SpecData))
	{
		OutFailureReason = NSLOCTEXT("ProtoCrafting", "MissingSpec", "No spec selected.");
		return false;
	}

	if (IsSpecUnlocked(SpecData))
	{
		OutFailureReason = NSLOCTEXT("ProtoCrafting", "SpecAlreadyUnlocked", "Spec already unpacked.");
		return false;
	}

	for (const FProtoHumanCheck& HumanRequirement : SpecData->HumanRequirements)
	{
		if (!IsValid(HumanComponent) || HumanComponent->GetEffectiveValue(HumanRequirement.HumanAttribute) < HumanRequirement.RequiredValue)
		{
			OutFailureReason = FText::Format(
				NSLOCTEXT("ProtoCrafting", "HumanRequirementFailed", "You need {0} {1} to unpack this spec."),
				UProtoHumanComponent::GetHumanAttributeDisplayName(HumanRequirement.HumanAttribute),
				FText::AsNumber(HumanRequirement.RequiredValue));
			return false;
		}
	}

	for (const FProtoTalentCheck& TalentRequirement : SpecData->TalentRequirements)
	{
		if (!IsValid(TalentRequirement.TalentData.Get()))
		{
			continue;
		}

		if (!IsValid(TalentComponent) || TalentComponent->GetTalentValue(TalentRequirement.TalentData.Get()) < TalentRequirement.RequiredValue)
		{
			OutFailureReason = FText::Format(
				NSLOCTEXT("ProtoCrafting", "TalentRequirementFailed", "You need {0} {1} to unpack this spec."),
				TalentRequirement.TalentData->DisplayName,
				FText::AsNumber(TalentRequirement.RequiredValue));
			return false;
		}
	}

	OutFailureReason = FText::GetEmpty();
	return true;
}

bool UProtoCraftingComponent::UnlockSpec(UProtoCraftingSpecData* SpecData)
{
	FText FailureReason;
	if (!CanUnlockSpec(SpecData, FailureReason))
	{
		return false;
	}

	UnlockedSpecs.Add(SpecData);
	OnCraftingSpecsChanged.Broadcast();
	return true;
}

bool UProtoCraftingComponent::CanCraftSpec(UProtoCraftingSpecData* SpecData, const UProtoInventoryComponent* InventoryComponent, FText& OutFailureReason) const
{
	if (!IsSpecUnlocked(SpecData))
	{
		OutFailureReason = NSLOCTEXT("ProtoCrafting", "SpecLocked", "Spec is not unpacked.");
		return false;
	}

	if (!IsValid(SpecData->CraftedItemData.Get()))
	{
		OutFailureReason = NSLOCTEXT("ProtoCrafting", "SpecMissingCraftedItem", "Spec has no crafted item.");
		return false;
	}

	if (!IsValid(InventoryComponent))
	{
		OutFailureReason = NSLOCTEXT("ProtoCrafting", "MissingInventory", "No inventory found.");
		return false;
	}

	for (const FProtoCraftingIngredient& Ingredient : SpecData->Ingredients)
	{
		if (!IsValid(Ingredient.ItemData.Get()))
		{
			continue;
		}

		if (!InventoryComponent->HasItem(Ingredient.ItemData.Get(), FMath::Max(1, Ingredient.Quantity)))
		{
			OutFailureReason = FText::Format(
				NSLOCTEXT("ProtoCrafting", "MissingIngredient", "Missing {0} x{1}."),
				Ingredient.ItemData->DisplayName,
				FText::AsNumber(FMath::Max(1, Ingredient.Quantity)));
			return false;
		}
	}

	OutFailureReason = FText::GetEmpty();
	return true;
}

int32 UProtoCraftingComponent::GetMaxCraftQuantity(UProtoCraftingSpecData* SpecData, const UProtoInventoryComponent* InventoryComponent) const
{
	FText FailureReason;
	if (!CanCraftSpec(SpecData, InventoryComponent, FailureReason))
	{
		return 0;
	}

	if (SpecData->Ingredients.IsEmpty())
	{
		return 1;
	}

	int32 MaxQuantity = TNumericLimits<int32>::Max();
	for (const FProtoCraftingIngredient& Ingredient : SpecData->Ingredients)
	{
		if (!IsValid(Ingredient.ItemData.Get()))
		{
			continue;
		}

		const int32 RequiredQuantity = FMath::Max(1, Ingredient.Quantity);
		MaxQuantity = FMath::Min(MaxQuantity, InventoryComponent->CountItem(Ingredient.ItemData.Get()) / RequiredQuantity);
	}

	return MaxQuantity == TNumericLimits<int32>::Max() ? 1 : FMath::Max(0, MaxQuantity);
}

bool UProtoCraftingComponent::CraftSpec(UProtoCraftingSpecData* SpecData, UProtoInventoryComponent* InventoryComponent)
{
	return CraftSpecQuantity(SpecData, InventoryComponent, 1);
}

bool UProtoCraftingComponent::CraftSpecQuantity(UProtoCraftingSpecData* SpecData, UProtoInventoryComponent* InventoryComponent, int32 Quantity)
{
	FText FailureReason;
	if (!CanCraftSpec(SpecData, InventoryComponent, FailureReason))
	{
		return false;
	}

	const int32 MaxCraftQuantity = GetMaxCraftQuantity(SpecData, InventoryComponent);
	if (MaxCraftQuantity <= 0)
	{
		return false;
	}

	const int32 RecipeRuns = FMath::Clamp(Quantity, 1, MaxCraftQuantity);

	for (const FProtoCraftingIngredient& Ingredient : SpecData->Ingredients)
	{
		if (IsValid(Ingredient.ItemData.Get()))
		{
			InventoryComponent->RemoveItem(Ingredient.ItemData.Get(), FMath::Max(1, Ingredient.Quantity) * RecipeRuns);
		}
	}

	return InventoryComponent->AddItem(SpecData->CraftedItemData.Get(), FMath::Max(1, SpecData->CraftedQuantity) * RecipeRuns);
}

FProtoSavedCraftingState UProtoCraftingComponent::MakeSaveData() const
{
	FProtoSavedCraftingState SaveData;
	for (const TObjectPtr<UProtoCraftingSpecData>& SpecDataPtr : UnlockedSpecs)
	{
		UProtoCraftingSpecData* SpecData = SpecDataPtr.Get();
		if (IsValid(SpecData))
		{
			SaveData.UnlockedSpecs.Add(TSoftObjectPtr<UProtoCraftingSpecData>(SpecData));
		}
	}

	return SaveData;
}

void UProtoCraftingComponent::ApplySaveData(const FProtoSavedCraftingState& SaveData)
{
	UnlockedSpecs.Reset();
	for (const TSoftObjectPtr<UProtoCraftingSpecData>& SavedSpec : SaveData.UnlockedSpecs)
	{
		UProtoCraftingSpecData* SpecData = SavedSpec.LoadSynchronous();
		if (IsValid(SpecData))
		{
			UnlockedSpecs.AddUnique(SpecData);
		}
	}

	ApplyStartingUnlockedSpecs();
	OnCraftingSpecsChanged.Broadcast();
}

void UProtoCraftingComponent::ApplyStartingUnlockedSpecs()
{
	for (const TObjectPtr<UProtoCraftingSpecData>& SpecDataPtr : StartingUnlockedSpecs)
	{
		UProtoCraftingSpecData* SpecData = SpecDataPtr.Get();
		if (IsValid(SpecData))
		{
			UnlockedSpecs.AddUnique(SpecData);
		}
	}
}
