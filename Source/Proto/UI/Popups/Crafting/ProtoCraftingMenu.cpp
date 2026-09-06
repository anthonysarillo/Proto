// Sarillo Creative Co.

#include "UI/Popups/Crafting/ProtoCraftingMenu.h"

#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/Components/ProtoCraftingComponent.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/PanelSlot.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Data/Crafting/ProtoCraftingSpecData.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "Data/Items/ProtoItemData.h"
#include "UI/Popups/ProtoQuantityPopup.h"
#include "UI/Popups/Crafting/ProtoCraftingSpecEntry.h"
#include "World/Crafting/ProtoCraftingStation.h"

void UProtoCraftingMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(CraftButton))
	{
		CraftButton->IsFocusable = false;
		CraftButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCraftClicked);
	}

	if (IsValid(CloseButton))
	{
		CloseButton->IsFocusable = false;
		CloseButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCloseClicked);
	}

	if (IsValid(CraftButtonText))
	{
		CraftButtonText->SetText(NSLOCTEXT("ProtoCraftingMenu", "CraftButton", "Craft"));
	}

	if (IsValid(CloseButtonText))
	{
		CloseButtonText->SetText(NSLOCTEXT("ProtoCraftingMenu", "CloseButton", "Close"));
	}
}

void UProtoCraftingMenu::NativeDestruct()
{
	if (IsValid(ActiveQuantityPopup))
	{
		ActiveQuantityPopup->RemoveFromParent();
		ActiveQuantityPopup = nullptr;
	}

	Super::NativeDestruct();
}

void UProtoCraftingMenu::OpenCraftingMenu(AProtoCraftingStation* NewCraftingStation, AProtoPlayer* NewPlayer)
{
	CraftingStation = NewCraftingStation;
	Player = NewPlayer;

	if (UProtoInventoryComponent* InventoryComponent = GetPlayerInventoryComponent())
	{
		InventoryComponent->OnInventoryChanged.RemoveDynamic(this, &ThisClass::HandleInventoryChanged);
		InventoryComponent->OnInventoryChanged.AddUniqueDynamic(this, &ThisClass::HandleInventoryChanged);
	}

	if (UProtoCraftingComponent* CraftingComponent = GetCraftingComponent())
	{
		CraftingComponent->OnCraftingSpecsChanged.RemoveDynamic(this, &ThisClass::HandleCraftingSpecsChanged);
		CraftingComponent->OnCraftingSpecsChanged.AddUniqueDynamic(this, &ThisClass::HandleCraftingSpecsChanged);
	}

	RebuildSpecList();
	SetVisibility(ESlateVisibility::Visible);
}

void UProtoCraftingMenu::CloseCraftingMenu()
{
	if (UProtoInventoryComponent* InventoryComponent = GetPlayerInventoryComponent())
	{
		InventoryComponent->OnInventoryChanged.RemoveDynamic(this, &ThisClass::HandleInventoryChanged);
	}

	if (UProtoCraftingComponent* CraftingComponent = GetCraftingComponent())
	{
		CraftingComponent->OnCraftingSpecsChanged.RemoveDynamic(this, &ThisClass::HandleCraftingSpecsChanged);
	}

	SetVisibility(ESlateVisibility::Collapsed);
	CraftingStation = nullptr;
	Player = nullptr;
	SelectedSpecData = nullptr;
	PendingCraftQuantitySpecData = nullptr;
	if (IsValid(ActiveQuantityPopup))
	{
		ActiveQuantityPopup->RemoveFromParent();
		ActiveQuantityPopup = nullptr;
	}
	OnCloseRequested.Broadcast();
}

void UProtoCraftingMenu::HandleCraftClicked()
{
	UProtoCraftingComponent* CraftingComponent = GetCraftingComponent();
	UProtoInventoryComponent* InventoryComponent = GetPlayerInventoryComponent();
	if (!IsValid(CraftingComponent) || !IsValid(InventoryComponent) || !IsValid(SelectedSpecData))
	{
		return;
	}

	FText FailureReason;
	if (IsValid(CraftingStation) && !CraftingStation->SupportsCraftingSpec(SelectedSpecData))
	{
		QueueCraftingMessage(NSLOCTEXT("ProtoCraftingMenu", "StationDoesNotSupportSpec", "This station cannot craft that."));
		RebuildSpecList();
		return;
	}

	if (!CraftingComponent->CanCraftSpec(SelectedSpecData, InventoryComponent, FailureReason))
	{
		QueueCraftingMessage(FailureReason);
		RefreshSelectedSpec();
		return;
	}

	const int32 MaxCraftQuantity = CraftingComponent->GetMaxCraftQuantity(SelectedSpecData, InventoryComponent);
	if (MaxCraftQuantity > 1 && QuantityPopupClass)
	{
		ShowCraftQuantityPopup(SelectedSpecData, MaxCraftQuantity);
		return;
	}

	CraftSelectedSpecQuantity(1);
}

void UProtoCraftingMenu::HandleCloseClicked()
{
	CloseCraftingMenu();
}

void UProtoCraftingMenu::HandleSpecSelected(UProtoCraftingSpecData* SpecData)
{
	SelectedSpecData = SpecData;
	RefreshSelectedSpec();
}

void UProtoCraftingMenu::HandleInventoryChanged()
{
	RebuildSpecList();
}

void UProtoCraftingMenu::HandleCraftingSpecsChanged()
{
	RebuildSpecList();
}

void UProtoCraftingMenu::HandleCraftQuantityConfirmed(int32 Quantity)
{
	if (IsValid(PendingCraftQuantitySpecData))
	{
		SelectedSpecData = PendingCraftQuantitySpecData;
	}

	if (IsValid(ActiveQuantityPopup))
	{
		ActiveQuantityPopup->RemoveFromParent();
	}

	PendingCraftQuantitySpecData = nullptr;
	ActiveQuantityPopup = nullptr;
	CraftSelectedSpecQuantity(Quantity);
}

void UProtoCraftingMenu::HandleCraftQuantityCanceled()
{
	if (IsValid(ActiveQuantityPopup))
	{
		ActiveQuantityPopup->RemoveFromParent();
	}

	PendingCraftQuantitySpecData = nullptr;
	ActiveQuantityPopup = nullptr;
}

void UProtoCraftingMenu::RebuildSpecList()
{
	if (!IsValid(SpecScrollBox))
	{
		return;
	}

	SpecScrollBox->ClearChildren();
	UProtoCraftingComponent* CraftingComponent = GetCraftingComponent();
	UProtoInventoryComponent* InventoryComponent = GetPlayerInventoryComponent();
	if (!IsValid(CraftingComponent) || !CraftingSpecEntryClass)
	{
		SelectedSpecData = nullptr;
		RefreshSelectedSpec();
		return;
	}

	TArray<UProtoCraftingSpecData*> Specs = CraftingComponent->GetUnlockedSpecs();
	Specs.RemoveAll([this](const UProtoCraftingSpecData* SpecData)
	{
		return IsValid(CraftingStation) && !CraftingStation->SupportsCraftingSpec(SpecData);
	});

	Specs.Sort([](const UProtoCraftingSpecData& A, const UProtoCraftingSpecData& B)
	{
		return A.DisplayName.ToString() < B.DisplayName.ToString();
	});

	if (IsValid(SelectedSpecData) && !Specs.Contains(SelectedSpecData))
	{
		SelectedSpecData = nullptr;
	}

	for (UProtoCraftingSpecData* SpecData : Specs)
	{
		if (!IsValid(SpecData))
		{
			continue;
		}

		UProtoCraftingSpecEntry* Entry = CreateWidget<UProtoCraftingSpecEntry>(GetOwningPlayer(), CraftingSpecEntryClass);
		if (!IsValid(Entry))
		{
			continue;
		}

		FText FailureReason;
		const bool bCanCraft = CraftingComponent->CanCraftSpec(SpecData, InventoryComponent, FailureReason);
		Entry->SetCraftingSpec(SpecData, bCanCraft, FailureReason);
		Entry->OnSpecSelected.AddUniqueDynamic(this, &ThisClass::HandleSpecSelected);

		UPanelSlot* PanelSlot = SpecScrollBox->AddChild(Entry);
		if (UScrollBoxSlot* ScrollBoxSlot = Cast<UScrollBoxSlot>(PanelSlot))
		{
			ScrollBoxSlot->SetPadding(SpecEntryPadding);
			ScrollBoxSlot->SetHorizontalAlignment(SpecEntryHorizontalAlignment);
			ScrollBoxSlot->SetVerticalAlignment(SpecEntryVerticalAlignment);
		}

		if (!IsValid(SelectedSpecData))
		{
			SelectedSpecData = SpecData;
		}
	}

	RefreshSelectedSpec();
}

void UProtoCraftingMenu::RefreshSelectedSpec()
{
	if (!IsValid(SelectedSpecData))
	{
		if (IsValid(SelectedSpecImage))
		{
			SelectedSpecImage->SetVisibility(ESlateVisibility::Collapsed);
		}
		if (IsValid(SelectedSpecNameText))
		{
			SelectedSpecNameText->SetText(NSLOCTEXT("ProtoCraftingMenu", "NoKnownSpecs", "No known specs."));
		}
		if (IsValid(SelectedSpecDescriptionText))
		{
			SelectedSpecDescriptionText->SetText(FText::GetEmpty());
		}
		if (IsValid(IngredientText))
		{
			IngredientText->SetText(FText::GetEmpty());
		}
		if (IsValid(CraftButton))
		{
			CraftButton->SetIsEnabled(false);
		}
		return;
	}

	const UProtoItemData* CraftedItemData = SelectedSpecData->CraftedItemData.Get();
	if (IsValid(SelectedSpecImage))
	{
		if (IsValid(CraftedItemData) && IsValid(CraftedItemData->InventoryImage.Get()))
		{
			SelectedSpecImage->SetBrushFromTexture(CraftedItemData->InventoryImage.Get());
			SelectedSpecImage->SetVisibility(ESlateVisibility::HitTestInvisible);
		}
		else
		{
			SelectedSpecImage->SetVisibility(ESlateVisibility::Collapsed);
		}
	}

	if (IsValid(SelectedSpecNameText))
	{
		SelectedSpecNameText->SetText(IsValid(CraftedItemData) && !CraftedItemData->DisplayName.IsEmpty()
			? CraftedItemData->DisplayName
			: SelectedSpecData->DisplayName);
	}

	if (IsValid(SelectedSpecDescriptionText))
	{
		SelectedSpecDescriptionText->SetText(!SelectedSpecData->Description.IsEmpty()
			? SelectedSpecData->Description
			: IsValid(CraftedItemData) ? CraftedItemData->Description : FText::GetEmpty());
	}

	bool bHasAllIngredients = false;
	TArray<FText> CraftingDetails;
	const FText Requirements = MakeRequirementText(SelectedSpecData);
	if (!Requirements.IsEmpty())
	{
		CraftingDetails.Add(Requirements);
	}

	const FText Ingredients = MakeIngredientText(SelectedSpecData, bHasAllIngredients);
	if (!Ingredients.IsEmpty())
	{
		CraftingDetails.Add(Ingredients);
	}

	if (IsValid(IngredientText))
	{
		IngredientText->SetText(FText::Join(FText::FromString(TEXT("\n\n")), CraftingDetails));
	}

	FText FailureReason;
	const bool bCanCraft = IsValid(GetCraftingComponent())
		&& GetCraftingComponent()->CanCraftSpec(SelectedSpecData, GetPlayerInventoryComponent(), FailureReason);
	if (IsValid(CraftButton))
	{
		CraftButton->SetIsEnabled(bCanCraft);
	}
}

bool UProtoCraftingMenu::CraftSelectedSpecQuantity(int32 Quantity)
{
	UProtoCraftingComponent* CraftingComponent = GetCraftingComponent();
	UProtoInventoryComponent* InventoryComponent = GetPlayerInventoryComponent();
	if (!IsValid(CraftingComponent) || !IsValid(InventoryComponent) || !IsValid(SelectedSpecData))
	{
		return false;
	}

	const int32 RecipeRuns = FMath::Max(1, Quantity);
	const UProtoItemData* CraftedItemData = SelectedSpecData->CraftedItemData.Get();
	const FText CraftedName = IsValid(CraftedItemData) ? CraftedItemData->DisplayName : SelectedSpecData->DisplayName;
	if (!CraftingComponent->CraftSpecQuantity(SelectedSpecData, InventoryComponent, RecipeRuns))
	{
		FText FailureReason;
		if (CraftingComponent->CanCraftSpec(SelectedSpecData, InventoryComponent, FailureReason))
		{
			FailureReason = NSLOCTEXT("ProtoCraftingMenu", "CraftFailed", "Could not craft that.");
		}
		QueueCraftingMessage(FailureReason);
		RefreshSelectedSpec();
		return false;
	}

	QueueCraftingMessage(FText::Format(
		NSLOCTEXT("ProtoCraftingMenu", "CraftedItemMessage", "Crafted {0} x{1}."),
		CraftedName,
		FText::AsNumber(RecipeRuns)));
	RebuildSpecList();
	return true;
}

void UProtoCraftingMenu::ShowCraftQuantityPopup(UProtoCraftingSpecData* SpecData, int32 MaxCraftQuantity)
{
	if (!QuantityPopupClass || !IsValid(SpecData) || MaxCraftQuantity <= 1)
	{
		return;
	}

	if (IsValid(ActiveQuantityPopup))
	{
		ActiveQuantityPopup->RemoveFromParent();
		ActiveQuantityPopup = nullptr;
	}

	PendingCraftQuantitySpecData = SpecData;
	ActiveQuantityPopup = CreateWidget<UProtoQuantityPopup>(GetOwningPlayer(), QuantityPopupClass);
	if (!IsValid(ActiveQuantityPopup))
	{
		PendingCraftQuantitySpecData = nullptr;
		return;
	}

	ActiveQuantityPopup->ConfigurePopup(
		NSLOCTEXT("ProtoCraftingMenu", "CraftQuantityPopupTitle", "Craft Quantity"),
		1,
		MaxCraftQuantity,
		1);
	ActiveQuantityPopup->OnConfirmed.AddUniqueDynamic(this, &ThisClass::HandleCraftQuantityConfirmed);
	ActiveQuantityPopup->OnCanceled.AddUniqueDynamic(this, &ThisClass::HandleCraftQuantityCanceled);
	ActiveQuantityPopup->AddToViewport(100);
}

UProtoCraftingComponent* UProtoCraftingMenu::GetCraftingComponent() const
{
	const AProtoPlayerState* ProtoPlayerState = IsValid(Player) ? Player->GetPlayerState<AProtoPlayerState>() : nullptr;
	return IsValid(ProtoPlayerState) ? ProtoPlayerState->GetCraftingComponent() : nullptr;
}

UProtoInventoryComponent* UProtoCraftingMenu::GetPlayerInventoryComponent() const
{
	return IsValid(Player) ? Player->GetInventoryComponent() : nullptr;
}

FText UProtoCraftingMenu::MakeRequirementText(UProtoCraftingSpecData* SpecData) const
{
	if (!IsValid(SpecData) || (SpecData->HumanRequirements.IsEmpty() && SpecData->TalentRequirements.IsEmpty()))
	{
		return FText::GetEmpty();
	}

	const AProtoPlayerState* ProtoPlayerState = IsValid(Player) ? Player->GetPlayerState<AProtoPlayerState>() : nullptr;
	const UProtoHumanComponent* HumanComponent = IsValid(ProtoPlayerState) ? ProtoPlayerState->GetHumanComponent() : nullptr;
	const UProtoTalentComponent* TalentComponent = IsValid(ProtoPlayerState) ? ProtoPlayerState->GetTalentComponent() : nullptr;

	TArray<FText> RequirementLines;
	RequirementLines.Add(NSLOCTEXT("ProtoCraftingMenu", "RequirementsHeader", "Requirements:"));

	for (const FProtoHumanCheck& HumanRequirement : SpecData->HumanRequirements)
	{
		const int32 RequiredValue = FMath::Clamp(HumanRequirement.RequiredValue, 1, 10);
		const int32 CurrentValue = IsValid(HumanComponent) ? HumanComponent->GetEffectiveValue(HumanRequirement.HumanAttribute) : 0;
		RequirementLines.Add(FText::Format(
			NSLOCTEXT("ProtoCraftingMenu", "HumanRequirementLineFormat", "{0} {1}/{2}"),
			UProtoHumanComponent::GetHumanAttributeDisplayName(HumanRequirement.HumanAttribute),
			FText::AsNumber(CurrentValue),
			FText::AsNumber(RequiredValue)));
	}

	for (const FProtoTalentCheck& TalentRequirement : SpecData->TalentRequirements)
	{
		if (!IsValid(TalentRequirement.TalentData.Get()))
		{
			continue;
		}

		const int32 RequiredValue = FMath::Clamp(TalentRequirement.RequiredValue, 1, 100);
		const int32 CurrentValue = IsValid(TalentComponent) ? TalentComponent->GetTalentValue(TalentRequirement.TalentData.Get()) : 0;
		RequirementLines.Add(FText::Format(
			NSLOCTEXT("ProtoCraftingMenu", "TalentRequirementLineFormat", "{0} {1}/{2}"),
			TalentRequirement.TalentData->DisplayName,
			FText::AsNumber(CurrentValue),
			FText::AsNumber(RequiredValue)));
	}

	return FText::Join(FText::FromString(TEXT("\n")), RequirementLines);
}

FText UProtoCraftingMenu::MakeIngredientText(UProtoCraftingSpecData* SpecData, bool& bOutHasAllIngredients) const
{
	bOutHasAllIngredients = true;
	if (!IsValid(SpecData))
	{
		bOutHasAllIngredients = false;
		return FText::GetEmpty();
	}

	const UProtoInventoryComponent* InventoryComponent = GetPlayerInventoryComponent();
	if (!IsValid(InventoryComponent))
	{
		bOutHasAllIngredients = false;
		return NSLOCTEXT("ProtoCraftingMenu", "MissingInventory", "No inventory found.");
	}

	TArray<FText> IngredientLines;
	IngredientLines.Add(NSLOCTEXT("ProtoCraftingMenu", "IngredientsHeader", "Ingredients:"));
	for (const FProtoCraftingIngredient& Ingredient : SpecData->Ingredients)
	{
		if (!IsValid(Ingredient.ItemData.Get()))
		{
			continue;
		}

		const int32 RequiredQuantity = FMath::Max(1, Ingredient.Quantity);
		const int32 OwnedQuantity = InventoryComponent->CountItem(Ingredient.ItemData.Get());
		const bool bHasIngredient = OwnedQuantity >= RequiredQuantity;
		bOutHasAllIngredients = bOutHasAllIngredients && bHasIngredient;
		IngredientLines.Add(FText::Format(
			NSLOCTEXT("ProtoCraftingMenu", "IngredientLineFormat", "{0} {1}/{2}"),
			Ingredient.ItemData->DisplayName,
			FText::AsNumber(OwnedQuantity),
			FText::AsNumber(RequiredQuantity)));
	}

	if (IngredientLines.IsEmpty())
	{
		return NSLOCTEXT("ProtoCraftingMenu", "NoIngredients", "No ingredients required.");
	}

	return FText::Join(FText::FromString(TEXT("\n")), IngredientLines);
}

void UProtoCraftingMenu::QueueCraftingMessage(const FText& Message) const
{
	if (Message.IsEmpty())
	{
		return;
	}

	if (AProtoPlayerController* PlayerController = IsValid(Player) ? Player->GetProtoPlayerController() : nullptr)
	{
		PlayerController->QueueGameplayPopupMessage(Message);
	}
}
